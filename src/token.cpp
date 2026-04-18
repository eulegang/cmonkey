#include <arcana.h>

#include "token.h"

bool monkey_is_space(char ch) {
  return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r';
}

bool monkey_is_ident(char ch) {
  return ('a' <= ch && ch <= 'z') || ('A' <= ch && ch <= 'Z');
}

bool monkey_is_integer(char ch) { return ('0' <= ch && ch <= '9'); }

bool monkey_not_newline(char ch) { return ch != '\n'; }

bool monkey_end_block_comment(void *st, char ch) {
  uint32_t *state = (uint32_t *)st;

  if (*state == 2) {
    return false;
  }

  switch (ch) {
  case '/': {
    if (*state == 1) {
      *state = 2;
    }
  } break;

  case '*':
    *state = 1;
    break;

  default:
    *state = 0;
  }

  return true;
}

#define token(T) (arcana_token_type) monkey_token::T
ssize_t monkey_tokenizer(size_t cur, arcana_slice content,
                         arcana_token_type *token_type) {

  arcana_slice window = arcana_slice_advance(content, cur);
  char ch = content.data[cur];
  ssize_t inc = 0;

  switch (ch) {
  case ' ':
  case '\t':
  case '\n':
  case '\r':
    return -arcana_util_take_while(window, monkey_is_space);

  case '0':
  case '1':
  case '2':
  case '3':
  case '4':
  case '5':
  case '6':
  case '7':
  case '8':
  case '9':
    *token_type = token(integer);

    return arcana_util_take_while(window, monkey_is_integer);

  case '/': {
    if (window.len > 1 && window.data[1] == '/') {
      return -arcana_util_take_while(window, monkey_not_newline);
    }

    uint32_t state;
    if (window.len > 1 && window.data[1] == '*') {
      return -arcana_util_take_stateful(window, &state,
                                        monkey_end_block_comment);
    }

    *token_type = token(div);
    return 1;
  }

  case '=':
    if ((inc = arcana_util_keyword(window, "=="))) {
      *token_type = token(eq);
      return inc;
    }

    *token_type = token(assign);
    return 1;

  case '!':
    if ((inc = arcana_util_keyword(window, "!="))) {
      *token_type = token(ne);
      return inc;
    }

    *token_type = token(bang);
    return 1;

  case '+':
    *token_type = token(plus);
    return 1;
  case '-':
    *token_type = token(minus);
    return 1;

  case '*':
    *token_type = token(mult);
    return 1;

  case ',':
    *token_type = token(comma);
    return 1;
  case ';':
    *token_type = token(semi);
    return 1;

  case '<':
    if ((inc = arcana_util_keyword(window, "<="))) {
      *token_type = token(le);
      return inc;
    }

    *token_type = token(lt);
    return 1;

  case '>':
    if ((inc = arcana_util_keyword(window, ">="))) {
      *token_type = token(ge);
      return inc;
    }

    *token_type = token(gt);
    return 1;

  case '(':
    *token_type = token(lparen);
    return 1;
  case ')':
    *token_type = token(rparen);
    return 1;
  case '{':
    *token_type = token(lbrace);
    return 1;
  case '}':
    *token_type = token(rbrace);
    return 1;

  case 'e':
    if ((inc = arcana_util_keyword(window, "else"))) {
      *token_type = token(otherwise);
      return inc;
    }
    break;

  case 'f':
    if ((inc = arcana_util_keyword(window, "fn"))) {
      *token_type = token(function);
      return inc;
    }

    if ((inc = arcana_util_keyword(window, "false"))) {
      *token_type = token(bool_f);
      return inc;
    }
    break;

  case 't':
    if ((inc = arcana_util_keyword(window, "true"))) {
      *token_type = token(bool_t);
      return inc;
    }

    break;

  case 'l':
    *token_type = token(let);
    if ((inc = arcana_util_keyword(window, "let")))
      return inc;
    break;

  case 'i':
    *token_type = token(cond);
    if ((inc = arcana_util_keyword(window, "if")))
      return inc;

    break;
  case 'r':
    *token_type = token(ret);
    if ((inc = arcana_util_keyword(window, "return")))
      return inc;
    break;
  }

  if (('a' <= ch && ch <= 'z') || ('A' <= ch && ch <= 'Z')) {
    *token_type = token(ident);
    return arcana_util_take_while(window, monkey_is_ident);
  }

  return 0;
}

arcana_token_table_t *monkey_token_table() {
  static arcana_token_table_t *table = nullptr;
  if (!table) {
    table = arcana_token_table_init();

    arcana_token_table_push(&table, "ident");
    arcana_token_table_push(&table, "integer");
    arcana_token_table_push(&table, "assign");
    arcana_token_table_push(&table, "plus");
    arcana_token_table_push(&table, "comma");
    arcana_token_table_push(&table, "semi");
    arcana_token_table_push(&table, "bang");
    arcana_token_table_push(&table, "minus");
    arcana_token_table_push(&table, "div");
    arcana_token_table_push(&table, "mult");
    arcana_token_table_push(&table, "eq");
    arcana_token_table_push(&table, "ne");
    arcana_token_table_push(&table, "lt");
    arcana_token_table_push(&table, "le");
    arcana_token_table_push(&table, "gt");
    arcana_token_table_push(&table, "ge");
    arcana_token_table_push(&table, "lparen");
    arcana_token_table_push(&table, "rparen");
    arcana_token_table_push(&table, "lbrace");
    arcana_token_table_push(&table, "rbrace");
    arcana_token_table_push(&table, "function");
    arcana_token_table_push(&table, "let");
    arcana_token_table_push(&table, "cond");
    arcana_token_table_push(&table, "otherwise");
    arcana_token_table_push(&table, "ret");
    arcana_token_table_push(&table, "bool_t");
    arcana_token_table_push(&table, "bool_f");
  }

  return table;
}

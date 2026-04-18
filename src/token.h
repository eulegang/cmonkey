#pragma once

#include "arcana.h"

enum class monkey_token : arcana_token_type {
  ident,

  integer,

  assign,
  plus,
  comma,
  semi,
  bang,
  minus,
  div,
  mult,
  eq,
  ne,

  lt,
  le,
  gt,
  ge,

  lparen,
  rparen,
  lbrace,
  rbrace,

  function,
  let,
  cond,      // if
  otherwise, // else
  ret,

  bool_t,
  bool_f,
};

ssize_t monkey_tokenizer(size_t, arcana_slice, arcana_token_type *);

arcana_token_table_t *monkey_token_table();

#pragma once

#include "arcana.h"

enum class monkey_token : arcana_token_type {
  ident,

  integer,

  assign,
  plus,
  comma,
  semi,

  lparen,
  rparen,
  lbrace,
  rbrace,

  function,
  let,
};

ssize_t monkey_tokenizer(size_t, arcana_slice, arcana_token_type *);

arcana_token_table_t *monkey_token_table();

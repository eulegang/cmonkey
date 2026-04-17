#include "gmock/gmock.h"
#include <arcana.h>
#include <mfile.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "token.h"
#include "utils.h"

#define token(T) (arcana_token_type) monkey_token::T

TEST(tokenize, comments_slices) {
  mfile file{"examples/comments.mk"};
  std::string_view sv = file;

  arcana_tokens_options opts = {
      .content = {.data = sv.data(), .len = sv.length()},
      .tokenizer = monkey_tokenizer,
  };

  arcana_tokens_error err;

  arcana_tokens *tokens = arcana_tokens_init(opts, &err);

  ASSERT_NE(tokens, nullptr)
      << std::format("position {} {}", err.pos, sv.substr(err.pos));

  EXPECT_THAT(testing::arcana_slices(tokens),
              ::testing::ElementsAre("let", "five", "=", "5", ";", "let", "ten",
                                     "=", "10", ";", "let", "add", "=", "fn",
                                     "(", "x", ",", "y", ")", "{", "x", "+",
                                     "y", ";", "}", ";", "let", "result", "=",
                                     "add", "(", "five", ",", "ten", ")", ";"));

  arcana_tokens_deinit(tokens);
}

TEST(tokenize, comments_token_types) {
  mfile file{"examples/intro.mk"};
  std::string_view sv = file;

  arcana_tokens_options opts = {
      .content = {.data = sv.data(), .len = sv.length()},
      .tokenizer = monkey_tokenizer,
  };

  arcana_tokens_error err;

  arcana_tokens *tokens = arcana_tokens_init(opts, &err);

  ASSERT_NE(tokens, nullptr)
      << std::format("position {} {}", err.pos, sv.substr(err.pos));

  EXPECT_THAT(testing::arcana_token_types(tokens),
              ::testing::ElementsAre(
                  token(let), token(ident), token(assign), token(integer),
                  token(semi), token(let), token(ident), token(assign),
                  token(integer), token(semi), token(let), token(ident),
                  token(assign), token(function), token(lparen), token(ident),
                  token(comma), token(ident), token(rparen), token(lbrace),
                  token(ident), token(plus), token(ident), token(semi),
                  token(rbrace), token(semi), token(let), token(ident),
                  token(assign), token(ident), token(lparen), token(ident),
                  token(comma), token(ident), token(rparen), token(semi)));

  arcana_tokens_deinit(tokens);
}

#include <arcana.h>
#include <mfile.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "token.h"
#include "utils.h"

#define token(T) monkey_token::T

TEST(tokenize, example2_slices) {
  mfile file{"examples/example.2.mk"};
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
              ::testing::ElementsAre("!", "-", "*", "/", "5", ";", "if", "(",
                                     "5", "<", "10", ")", "{", "return", "true",
                                     ";", "}", "else", "{", "return", "false",
                                     ";", "}", ";", "10", "==", "10", ";", "10",
                                     "!=", "9", ";"

                                     ));

  arcana_tokens_deinit(tokens);
}

TEST(tokenize, example2_token_types) {
  mfile file{"examples/example.2.mk"};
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
                  token(bang), token(minus), token(mult), token(div),
                  token(integer), token(semi), token(cond), token(lparen),
                  token(integer), token(lt), token(integer), token(rparen),
                  token(lbrace), token(ret), token(bool_t), token(semi),
                  token(rbrace), token(otherwise), token(lbrace), token(ret),
                  token(bool_f), token(semi), token(rbrace), token(semi),
                  token(integer), token(eq), token(integer), token(semi),
                  token(integer), token(ne), token(integer), token(semi)

                      ));

  arcana_tokens_deinit(tokens);
}

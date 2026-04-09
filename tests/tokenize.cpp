
#include <mfile.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "langtk.h"
#include "token.h"

using ::testing::BeginEndDistanceIs;

TEST(tokenize, basic) {
  mfile file{"example/intro.mk"};
  monkey_tokenizer tok;

  langtk::tokens<monkey_token> tokens{file, tok, 16};

  EXPECT_THAT(tokens, BeginEndDistanceIs(3));
}

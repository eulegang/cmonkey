#include "token.h"
#include "langtk.h"

langtk::token_result monkey_tokenizer::tokenize(langtk::token_buffer &buf,
                                                monkey_token *token) {

  (void)buf;
  (void)token;
  return langtk::token_result::done;
}

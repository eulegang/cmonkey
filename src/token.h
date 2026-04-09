#pragma once

#include "langtk.h"
#include <cstdint>

enum class monkey_token : uint64_t { let };

class monkey_tokenizer : public langtk::tokenizer<monkey_token> {
public:
  langtk::token_result tokenize(langtk::token_buffer &,
                                monkey_token *) override;
};

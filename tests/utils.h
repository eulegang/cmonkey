#pragma once

#include <arcana.h>
#include <string_view>
#include <vector>

std::ostream &operator<<(std::ostream &, const arcana_token_type &);

namespace testing {
std::vector<std::string_view> arcana_slices(arcana_tokens_t *);
std::vector<arcana_token_type> arcana_token_types(arcana_tokens_t *);
} // namespace testing

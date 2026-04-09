#include "langtk.h"

using langtk::token_buffer;

token_buffer::token_buffer(std::string_view sv)
    : _data{sv.data()}, _off{0}, _len{sv.length()} {}

token_buffer &token_buffer::operator+=(size_t amount) {
  _off += amount;
  assert(_off <= _len);

  return *this;
}

char token_buffer::peek() { return _data[_off]; }

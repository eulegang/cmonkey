#pragma once

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <new>
#include <sys/mman.h>
#include <unistd.h>

namespace langtk {

class token_buffer final {
  const char *_data;
  size_t _off;
  size_t _len;

public:
  token_buffer(std::string_view sv);

  token_buffer &operator+=(size_t x);
  char peek();
};

template <typename T>
concept Token = requires(T t, size_t backing) {
  sizeof(T) == sizeof(uint32_t);
  (size_t)t;
  T(backing);
};

enum class token_result {
  success,
  done,
  fail,
};

template <Token token> class tokenizer {
public:
  virtual token_result tokenize(token_buffer &, token *) = 0;
};

template <Token token> class location {
  token tok;
  uint16_t start;
  uint16_t len;
};

template <Token token> class token_iter {
  const char *_cur;

public:
  token_iter(const char *cur) : _cur{cur} {}
  location<token> operator*() const {}
  token_iter<token> &operator++(int);
};

template <Token token> class tokens final {
  using index = uint16_t;

  std::shared_ptr<void> _base;

  struct tokens_header {
    size_t len;
    size_t cap;
    const char *base;
  };

  tokens_header *header() {
    tokens_header *hdr = (tokens_header *)_base.get();
    return hdr - 1;
  }

  static void base_deleter(void *ptr) {
    tokens_header *hdr = (tokens_header *)ptr;
    hdr -= 1;

    munmap(hdr, hdr->cap);
  }

public:
  tokens(std::string_view content, tokenizer<token> &tokenizer, size_t pages) {
    int pagesize = getpagesize();
    size_t cap = pages * pagesize;
    void *out =
        mmap(0, cap, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);

    if (out == MAP_FAILED) {
      throw std::bad_alloc();
    }

    tokens_header *hdr = (tokens_header *)out;
    hdr->cap = cap;
    hdr->len = 0;
    hdr->base = content.data();

    _base = std::shared_ptr<void>(hdr + 1, base_deleter);

    token_buffer buf{content};
    token_buffer cur = buf;

    token_result res;
    token t;
    do {
      res = tokenizer.tokenize(cur, &t);

      buf = cur;
    } while (res == token_result::success);
  }

  index len() const { return header()->len; }

  token operator[](index i) const {
    token *base = _base;
    assert(i < header()->len);
    return base[i];
  }

  token_iter<token> begin() const {}
  token_iter<token> end() const;
};

} // namespace langtk

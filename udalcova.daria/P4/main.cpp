#include <iostream>
#include <cctype>
#include <cstdlib>

namespace udalcova {
  const int errorCode = 1;

  size_t length(const char *str) noexcept
  {
    size_t i = 0;
    while (str[i] != '\0') {
      ++i;
    }
    return i;
  }

  bool contains(const char *str, char c) noexcept
  {
    for (size_t i = 0; str[i] != '\0'; ++i) {
      if (str[i] == c) {
        return true;
      }
    }
    return false;
  }

  void exclude(const char *first, const char *second, char *dst) noexcept
  {
    size_t k = 0;
    for (size_t i = 0; first[i] != '\0'; ++i) {
      if (!contains(second, first[i])) {
        dst[k] = first[i];
        ++k;
      }
    }
    dst[k] = '\0';
  }

  void upper(const char *src, char *dst) noexcept
  {
    size_t i = 0;
    for (; src[i] != '\0'; ++i) {
      dst[i] = static_cast< char >(std::tolower(static_cast< unsigned char >(src[i])));
    }
    dst[i] = '\0';
  }

  char *read(std::istream &in)
  {
    constexpr size_t capacity = 16;
    constexpr size_t maxSize = static_cast< size_t >(-1);
    size_t cap = capacity;
    size_t len = 0;
    char *buf = static_cast< char * >(std::malloc(cap));
    char c = 0;
    for (; buf != nullptr && in.get(c) && c != '\n';) {
      if (len + 1 == cap) {
        if (cap > maxSize / 2) {
          std::free(buf);
          return nullptr;
        }
        cap *= 2;
        char *const tmp = static_cast< char * >(std::realloc(buf, cap));
        if (tmp == nullptr) {
          std::free(buf);
          return nullptr;
        }
        buf = tmp;
      }
      buf[len] = c;
      ++len;
    }
    if (buf != nullptr && len == 0) {
      std::free(buf);
      return nullptr;
    }
    if (buf != nullptr) {
      buf[len] = '\0';
    }
    return buf;
  }

  int process(std::istream &in, std::ostream &out, std::ostream &err)
  {
    char *const src = read(in);
    if (src == nullptr) {
      err << "Входные данные не предоставлены\n";
      return errorCode;
    }
    char *const res = static_cast< char * >(std::malloc(length(src) + 1));
    if (res == nullptr) {
      err << "не удалось выделить памят\n";
      std::free(src);
      return errorCode;
    }
    exclude(src, "abc", res);
    out << res << "\n";
    upper(src, res);
    out << res << "\n";

    std::free(res);
    std::free(src);
    return 0;
  }
}

int main()
{
  return udalcova::process(std::cin, std::cout, std::cerr);
}


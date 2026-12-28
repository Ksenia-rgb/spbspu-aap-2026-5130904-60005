#include <cctype>
#include <cstddef>
#include <iostream>
#include <new>

namespace tanriverdi
{
  std::size_t getLength(const char *str) noexcept
  {
    std::size_t length = 0;

    while (str[length] != '\0')
    {
      ++length;
    }

    return length;
  }

  char *removeExtraSpaces(const char *src, char *dst) noexcept
  {
    char *out = dst;
    bool pending_space = false;

    for (; *src != '\0'; ++src)
    {
      if (*src == ' ')
      {
        pending_space = (out != dst);
      }
      else
      {
        if (pending_space)
        {
          *out++ = ' ';
          pending_space = false;
        }
        *out++ = *src;
      }
    }

    *out = '\0';
    return dst;
  }

  char *appendDigits(const char *first, const char *second, char *dst) noexcept
  {
    char *out = dst;

    for (; *first != '\0'; ++first)
    {
      *out++ = *first;
    }

    for (; *second != '\0'; ++second)
    {
      if (std::isdigit(static_cast< unsigned char >(*second)))
      {
        *out++ = *second;
      }
    }

    *out = '\0';
    return dst;
  }

  char *readLine(std::istream &in)
  {
    const std::size_t initial_capacity = 16;
    const std::size_t growth_factor = 2;

    std::size_t capacity = initial_capacity;
    std::size_t size = 0;

    char *buf = new char[capacity];

    char c = 0;

    while (in.get(c) && c != '\n')
    {
      if (size + 1 >= capacity)
      {
        const std::size_t new_capacity = capacity * growth_factor;

        char *bigger = nullptr;

        try
        {
          bigger = new char[new_capacity];
        }
        catch (const std::bad_alloc &)
        {
          delete[] buf;
          throw;
        }

        for (std::size_t i = 0; i < size; ++i)
        {
          bigger[i] = buf[i];
        }

        delete[] buf;
        buf = bigger;
        capacity = new_capacity;
      }

      buf[size++] = c;
    }

    if (!in && size == 0)
    {
      delete[] buf;
      return nullptr;
    }

    buf[size] = '\0';

    return buf;
  }
}

int main()
{
  const int error_code = 1;

  char *line = nullptr;
  char *res1 = nullptr;
  char *res2 = nullptr;

  try
  {
    line = tanriverdi::readLine(std::cin);

    if (!line)
    {
      std::cerr << "error: no input\n";
      return error_code;
    }

    res1 = new char[tanriverdi::getLength(line) + 1];

    tanriverdi::removeExtraSpaces(line, res1);

    std::cout << res1 << '\n';

    const char *const second = "g1h2k";

    const std::size_t len2 = tanriverdi::getLength(line) + tanriverdi::getLength(second) + 1;

    res2 = new char[len2];

    tanriverdi::appendDigits(line, second, res2);

    std::cout << res2 << '\n';
  }
  catch (const std::bad_alloc &)
  {
    std::cerr << "error: not enough memory\n";
    delete[] line;
    delete[] res1;
    delete[] res2;
    return error_code;
  }

  delete[] line;
  delete[] res1;
  delete[] res2;
  return 0;
}

#include <cctype>
#include <cstddef>
#include <iostream>

namespace khrapova
{

  const int success = 0;
  const int input_error_code = 1;
  const int memory_error_code = 1;
  const size_t alphabet_size = 26;
  const size_t initial_memory = 16;

  size_t getLength(const char *s)
  {
    size_t length = 0;
    while (s[length] != '\0')
    {
      ++length;
    }
    return length;
  }

  char *appendDigits(char *dest, const char *src1, const char *src2)
  {
    size_t len = 0;
    for (size_t i = 0; src1[i] != '\0'; ++i)
    {
      dest[len++] = src1[i];
    }
    for (size_t i = 0; src2[i] != '\0'; ++i)
    {
      if (std::isdigit(static_cast< unsigned char >(src2[i])))
      {
        dest[len++] = src2[i];
      }
    }

    dest[len] = '\0';
    return dest;
  }

  char *makeLatinUnion(char *dest, const char *src1, const char *src2)
  {
    bool seen[alphabet_size] = {};
    const char *const sources[] = {src1, src2};
    for (size_t k = 0; k < 2; ++k)
    {
      for (size_t i = 0; sources[k][i] != '\0'; ++i)
      {
        const unsigned char c = static_cast< unsigned char >(sources[k][i]);
        if (std::isalpha(c))
        {
          const int idx = std::tolower(c) - 'a';
          if (idx >= 0 && static_cast< size_t >(idx) < alphabet_size)
          {
            seen[idx] = true;
          }
        }
      }
    }
    size_t n = 0;
    for (size_t i = 0; i < alphabet_size; ++i)
    {
      if (seen[i])
      {
        dest[n++] = static_cast< char >('a' + i);
      }
    }
    dest[n] = '\0';
    return dest;
  }

  char *allocate(size_t n)
  {
    try
    {
      return new char[n];
    }
    catch (...)
    {
      return nullptr;
    }
  }

  char *readString(std::istream &in)
  {
    size_t memory = initial_memory;
    size_t length = 0;
    char *buffer = allocate(memory);
    if (buffer == nullptr)
    {
      return nullptr;
    }

    in >> std::noskipws;
    char c = 0;
    while (in >> c && c != '\n')
    {
      if (length + 1 >= memory)
      {
        const size_t new_memory = memory * 2;
        char *const new_buffer = allocate(new_memory);
        if (new_buffer == nullptr)
        {
          delete[] buffer;
          in >> std::skipws;
          return nullptr;
        }
        for (size_t i = 0; i < length; ++i)
        {
          new_buffer[i] = buffer[i];
        }
        delete[] buffer;
        buffer = new_buffer;
        memory = new_memory;
      }
      buffer[length++] = c;
    }
    in >> std::skipws;

    buffer[length] = '\0';
    return buffer;
  }

  int process(std::istream &in, std::ostream &out, std::ostream &err)
  {
    const char *const second16 = "g1h2k";
    const char *const second20 = "def_ghk";

    char *const main_string = readString(in);
    if (main_string == nullptr)
    {
      err << "не удалось выделить память\n";
      return memory_error_code;
    }
    if (in.bad() || main_string[0] == '\0')
    {
      err << "не удалось считать строку\n";
      delete[] main_string;
      return input_error_code;
    }

    char *const result16 = allocate(getLength(main_string) + getLength(second16) + 1);
    char *const result20 = allocate(alphabet_size + 1);
    if (result16 == nullptr || result20 == nullptr)
    {
      err << "не удалось выделить память\n";
      delete[] result16;
      delete[] result20;
      delete[] main_string;
      return memory_error_code;
    }

    appendDigits(result16, main_string, second16);
    makeLatinUnion(result20, main_string, second20);

    out << result20 << '\n';
    out << result16 << '\n';

    delete[] result16;
    delete[] result20;
    delete[] main_string;
    return success;
  }

}

int main()
{
  return khrapova::process(std::cin, std::cout, std::cerr);
}

#include <iostream>
#include <cstddef>
#include <cctype>
#include <limits>
#include <stdexcept>
#include <new>

namespace usmanov
{
  char *readLine(std::istream &input, std::size_t &length)
  {
    constexpr std::size_t initial_capacity = 16;
    constexpr std::size_t growth_factor = 2;

    std::size_t capacity = initial_capacity;
    char *buffer = new char[capacity];
    length = 0;
    char c = 0;
    while (input.get(c) && c != '\n')
    {
      if (length + 1 >= capacity)
      {
        if (capacity > std::numeric_limits< std::size_t >::max() / growth_factor)
        {
          delete[] buffer;
          throw std::overflow_error("Capacity overflow");
        }
        const std::size_t new_capacity = capacity * growth_factor;
        char *new_buffer = nullptr;
        try
        {
          new_buffer = new char[new_capacity];
        }
        catch (...)
        {
          delete[] buffer;
          throw;
        }
        for (std::size_t i = 0; i < length; ++i)
        {
          new_buffer[i] = buffer[i];
        }
        delete[] buffer;
        buffer = new_buffer;
        capacity = new_capacity;
      }
      buffer[length++] = c;
    }

    if (length == 0 && !input && !input.eof())
    {
      delete[] buffer;
      throw std::runtime_error("Input error");
    }

    buffer[length] = '\0';
    return buffer;
  }

  void convertUppToLow(char *str)
  {
    for (std::size_t i = 0; str[i] != '\0'; ++i)
    {
      const unsigned char ch = static_cast< unsigned char >(str[i]);
      if (std::isupper(ch))
      {
        str[i] = static_cast< char >(std::tolower(ch));
      }
    }
  }

  void removeDigits(char *str)
  {
    std::size_t write_idx = 0;
    for (std::size_t read_idx = 0; str[read_idx] != '\0'; ++read_idx)
    {
      const unsigned char ch = static_cast< unsigned char >(str[read_idx]);
      if (!std::isdigit(ch))
      {
        str[write_idx++] = str[read_idx];
      }
    }
    str[write_idx] = '\0';
  }
}

int main()
{
  const int error_memory = 1;
  const int error_input_or_overflow = 2;

  char *line = nullptr;
  try
  {
    std::size_t length = 0;
    line = usmanov::readLine(std::cin, length);

    if (length == 0 && std::cin.eof())
    {
      delete[] line;
      std::cerr << "Empty input\n";
      return error_input_or_overflow;
    }

    usmanov::convertUppToLow(line);
    std::cout << line << '\n';

    usmanov::removeDigits(line);
    std::cout << line << '\n';

    delete[] line;
  }
  catch (const std::bad_alloc &e)
  {
    delete[] line;
    std::cerr << e.what() << '\n';
    return error_memory;
  }
  catch (const std::exception &e)
  {
    delete[] line;
    std::cerr << e.what() << '\n';
    return error_input_or_overflow;
  }

  return 0;
}

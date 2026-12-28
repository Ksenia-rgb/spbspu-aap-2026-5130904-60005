#include <cctype>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <new>

namespace laptev {
  const std::size_t INITIAL_CAPACITY = 16;
  const char* const INPUT_MEMORY_ERROR = "Error: Failed to allocate memory.";
  const char* const EMPTY_INPUT_ERROR = "Error: Empty input.";
  const char* const RESULT_MEMORY_ERROR = "Error: Failed to allocate memory for results.";

  std::size_t latRmv(const char* src, char* dest)
  {
    std::size_t j = 0;
    for (std::size_t i = 0; src[i] != '\0'; ++i) {
      if (!std::isalpha(static_cast< unsigned char >(src[i]))) {
        dest[j++] = src[i];
      }
    }
    dest[j] = '\0';
    return j;
  }

  std::size_t rmvVow(const char* src, char* dest)
  {
    std::size_t j = 0;
    for (std::size_t i = 0; src[i] != '\0'; ++i) {
      const char lower = static_cast< char >(std::tolower(static_cast< unsigned char >(src[i])));
      if (lower != 'a' && lower != 'e' && lower != 'i' && lower != 'o' && lower != 'u') {
        dest[j++] = src[i];
      }
    }
    dest[j] = '\0';
    return j;
  }

  char* readLine(std::size_t* out_len)
  {
    std::size_t capacity = INITIAL_CAPACITY;
    std::size_t length = 0;

    char* buffer = new (std::nothrow) char[capacity];
    if (!buffer) {
      return nullptr;
    }

    char c = 0;
    while (std::cin.get(c) && c != '\n') {
      if (length + 1 >= capacity) {
        capacity *= 2;
        char* const temp = new (std::nothrow) char[capacity];
        if (!temp) {
          delete[] buffer;
          return nullptr;
        }

        for (std::size_t i = 0; i < length; ++i) {
          temp[i] = buffer[i];
        }
        delete[] buffer;
        buffer = temp;
      }
      buffer[length++] = c;
    }
    buffer[length] = '\0';
    *out_len = length;
    return buffer;
  }
}

int main()
{
  std::size_t length = 0;
  char* const input = laptev::readLine(&length);

  if (!input) {
    std::cerr << laptev::INPUT_MEMORY_ERROR << std::endl;
    return EXIT_FAILURE;
  }

  if (length == 0) {
    delete[] input;
    std::cerr << laptev::EMPTY_INPUT_ERROR << std::endl;
    return EXIT_FAILURE;
  }

  char* const res1 = new (std::nothrow) char[length + 1];
  char* const res2 = new (std::nothrow) char[length + 1];

  if (!res1 || !res2) {
    delete[] input;
    delete[] res1;
    delete[] res2;
    std::cerr << laptev::RESULT_MEMORY_ERROR << std::endl;
    return EXIT_FAILURE;
  }

  laptev::latRmv(input, res1);
  laptev::rmvVow(input, res2);

  std::cout << res1 << "\n";
  std::cout << res2 << "\n";

  delete[] input;
  delete[] res1;
  delete[] res2;

  return EXIT_SUCCESS;
}

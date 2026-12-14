#include <iostream>
#include <cstring>

char* rmvRow(const char* str, char* str_rmv_row)
{
  size_t index = 0;
  const size_t len = strlen(str);

  for (size_t i = 0; i < len; i++)
  {
    if (!(strchr("AEIOUYaeiouy", str[i])))
    {
      str_rmv_row[index++] = str[i];
    }
  }

  str_rmv_row[index] = '\0';
  std::cout << str_rmv_row << '\n';
  return str_rmv_row;
}

char* repSym(const char* str, char* rep_sym)
{
  size_t count_symb = 0, index = 0;
  for (size_t i = 0; i < strlen(str); i++)
  {
    count_symb = 0;

    for (size_t v = 0; v <= strlen(str); v++)
    {
      if (str[i] == str[v])
      {
        count_symb++;
      }
    }

    if (count_symb > 1)
    {
      if (!strchr(rep_sym, str[i]))
      {
        rep_sym[index++] = str[i];
        rep_sym[index] = '\0';
      }
    }
  }
  rep_sym[index] = '\0';
  std::cout << rep_sym << "\n";
  return rep_sym;
}

int main()
{
  const size_t sizz = 8;
  const char err = 1;
  size_t start_size = sizz, len = 0;
  char* str = new char[start_size];

  char symb = 0;

  while (std::cin.get(symb) && symb != '\n')
  {
    if (!std::cin)
    {
      return err;
    }

    if (len + 1 >= start_size)
    {
      start_size *= 2;
      char* const str_new = new char[start_size];
      std::memcpy(str_new, str, len);
      delete[] str;
      str = str_new;
    }
    str[len] = symb;
    len++;
  }
  if (len == 0)

  {
    delete[] str;
    std::cerr << "null input\n";
    return err;
  }
  str[len] = '\0';
   const size_t lens = strlen(str);
  char* const str_rmv_row = new char[lens + 1];
  char* const rep_sym = new char[lens + 1];
  rep_sym[0] = '\0';
  rmvRow(str, str_rmv_row);
  repSym(str, rep_sym);
  delete[] str_rmv_row;
  delete[] rep_sym;
  delete[] str;
  return 0;
}

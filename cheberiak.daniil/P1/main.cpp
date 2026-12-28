#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <limits>

namespace cheberiak
{
  class MonInc
  {
    const std::size_t first_element_ = 1;
    std::size_t count_ = 0, ans_for_6_ = 0, current_length_6_ = 1;
    int previous_ = 0;
  public:
    std::size_t operator()(int n)
    {
      if (count_ == 0)
      {
        ans_for_6_ = 1;
      }
      if (count_ >= first_element_)
      {
        if (n < previous_)
        {
          current_length_6_ = 1;
        }
        else
        {
          if (current_length_6_ > std::numeric_limits< std::size_t >::max() - 1)
          {
            throw std::overflow_error("");
          }
          current_length_6_ += 1;
        }
        if (current_length_6_ > ans_for_6_)
        {
          ans_for_6_ = current_length_6_;
        }
      }
      if (count_ > std::numeric_limits< std::size_t >::max() - 1)
      {
        throw std::overflow_error("");
      }
      count_++;
      previous_ = n;
      return ans_for_6_;
    }

    std::size_t getResult() const
    {
      return ans_for_6_;
    }
  };

  class SumDup
  {
    const std::size_t second_element_ = 2;
    std::size_t count_ = 0, ans_for_15_ = 0;
    int previous_ = 0, before_previous_ = 0;
  public:
    std::size_t operator()(int n)
    {
      if (count_ >= second_element_)
      {
        if (static_cast< long long >(n) == static_cast< long long >(previous_) + before_previous_)
        {
          if (ans_for_15_ > std::numeric_limits< std::size_t >::max() - 1)
          {
            throw std::overflow_error("");
          }
          ans_for_15_ += 1;
        }
      }
      if (count_ > std::numeric_limits< std::size_t >::max() - 1)
      {
        throw std::overflow_error("");
      }
      count_++;
      before_previous_ = previous_;
      previous_ = n;
      return ans_for_15_;
    }

    std::size_t getResult() const
    {
      return ans_for_15_;
    }

    std::size_t getCount() const
    {
      return count_;
    }
  };
}

int main()
{
  int n = 0;
  const int exit_code_good = 0;
  const int exit_code_incorrect_input = 1;
  const int exit_code_short_seq = 2;
  const std::size_t min_sequence_length = 3;

  cheberiak::SumDup sum_dup;
  cheberiak::MonInc mon_inc;

  bool mon_ok = true;
  bool sum_ok = true;

  while (std::cin >> n)
  {
    if (n == 0)
    {
      break;
    }

    if (mon_ok)
    {
      try
      {
        mon_inc(n);
      }
      catch (const std::overflow_error &)
      {
        mon_ok = false;
        std::cerr << "MonInc: counter overflow\n";
      }
    }

    if (sum_ok)
    {
      try
      {
        sum_dup(n);
      }
      catch (const std::overflow_error &)
      {
        sum_ok = false;
        std::cerr << "SumDup: counter overflow\n";
      }
    }
  }

  if (std::cin.fail())
  {
    std::cerr << "Error: invalid input\n";
    return exit_code_incorrect_input;
  }

  if (mon_ok)
  {
    std::cout << mon_inc.getResult() << std::endl;
  }

  if (sum_ok)
  {
    if (sum_dup.getCount() < min_sequence_length)
    {
      std::cerr << "Sequence is too short";
      sum_ok = false;
    }
    else
    {
      std::cout << sum_dup.getResult() << std::endl;
    }
  }

  if (!mon_ok || !sum_ok)
  {
    return exit_code_short_seq;
  }

  return exit_code_good;
}

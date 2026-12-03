#include <cstddef>
#include <iostream>
#include <stdexcept>

namespace cheberiak {
  class MonInc {
    const std::size_t first_element_ = 1;
  public:
    std::size_t count = 0, ans_for_6 = 0, current_length_6 = 1;
    int previous = 0;
    std::size_t longestNonDecreasing(int n)
    {
      if (count == 0) {
        ans_for_6 = 1;
      }
      if (count >= first_element_) {
        if (n < previous) {
          current_length_6 = 1;
        } else {
          current_length_6 += 1;
        }
        if (current_length_6 > ans_for_6) {
          ans_for_6 = current_length_6;
        }
      }
      count++;
      previous = n;
      return ans_for_6;
    }
  };

  class SumDup {
    const std::size_t second_element_ = 2;
  public:
    std::size_t count = 0, ans_for_15 = 0;
    int previous = 0, before_previous = 0;
    std::size_t countPreviousSum(int n)
    {
      if (count >= second_element_) {
        if (static_cast< long long >(n) == static_cast< long long >(previous) + before_previous) {
          ans_for_15 += 1;
        }
      }
      count++;
      before_previous = previous;
      previous = n;
      return ans_for_15;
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
  while (std::cin >> n) {
    if (n == 0) {
      break;
    }
    mon_inc.longestNonDecreasing(n);
    sum_dup.countPreviousSum(n);
  }
  if (std::cin.fail()) {
    std::cerr << "Error: invalid input\n";
    return exit_code_incorrect_input;
  }
  std::cout << mon_inc.ans_for_6 << std::endl;
  if (sum_dup.count < min_sequence_length) {
    std::cerr << "Sequence is too short";
    return exit_code_short_seq;
  }
  std::cout << sum_dup.ans_for_15 << std::endl;
  return exit_code_good;
}

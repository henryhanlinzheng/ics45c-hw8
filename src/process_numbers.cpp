#include "process_numbers.hpp"

#include <algorithm>
#include <istream>
#include <iterator>
#include <ostream>
#include <vector>

void split_odd_even(std::istream& numbers, 
                    std::ostream& odds, std::ostream& evens) {
    std::vector<int> nums(std::istream_iterator<int>{numbers}, std::istream_iterator<int>{});
    std::ranges::sort(nums);

    std::ranges::copy_if(nums, std::ostream_iterator<int>{odds, " "}, [](int n) { return n % 2 != 0; });
    odds << '\n';
    std::ranges::copy_if(nums, std::ostream_iterator<int>{evens, "\n"}, [](int n) { return n % 2 == 0; });
}
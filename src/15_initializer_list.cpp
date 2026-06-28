// 15_initializer_list.cpp
//
// std::initializer_list<T> is the lighter alternative to a variadic template when
// all the arguments are the SAME type. It is what makes brace lists like
// {1, 2, 3} work, and a constructor taking std::initializer_list<T> accepts any
// number of T values.
//
// It is simpler and faster to compile than a variadic template, but it has two
// limits and one notorious gotcha:
//   - All elements must share one type (it is homogeneous).
//   - Elements are const; you cannot move out of an initializer_list.
//   - GOTCHA: when a type has an initializer_list constructor, brace init {} will
//     PREFER it, sometimes hijacking the constructor you meant to call.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/15_initializer_list src/15_initializer_list.cpp

#include <iostream>
#include <format>
#include <initializer_list>
#include <vector>
#include <numeric>

// A function taking a homogeneous list of ints.
int sum(std::initializer_list<int> xs) {
    return std::accumulate(xs.begin(), xs.end(), 0); // it is iterable
}

// A variadic template, by contrast, accepts MIXED types.
template <class... Args>
auto sum_mixed(Args... args) { return (args + ... + 0); }

int main() {
    std::cout << std::format("sum({{1,2,3,4}}) = {}  (initializer_list: same type)\n",
                             sum({1, 2, 3, 4}));
    std::cout << std::format("sum_mixed(1, 2.5, 3) = {}  (variadic template: mixed)\n",
                             sum_mixed(1, 2.5, 3));

    // ---- The {} versus () gotcha, shown with std::vector ----
    std::vector<int> a(3, 7);  // () : 3 copies of 7  -> [7, 7, 7]
    std::vector<int> b{3, 7};  // {} : the initializer_list -> [3, 7]

    std::cout << "\nThe brace gotcha with std::vector<int>:\n";
    std::cout << "  vector<int> a(3, 7);  -> size " << a.size() << ": ";
    for (int x : a) std::cout << x << ' ';
    std::cout << "  (() means 3 sevens)\n";
    std::cout << "  vector<int> b{3, 7};  -> size " << b.size() << ": ";
    for (int x : b) std::cout << x << ' ';
    std::cout << "  ({} means the list 3,7)\n";

    std::cout << "\nBecause vector has an initializer_list constructor, {} prefers it,\n"
                 "so {3, 7} is a two-element list, not 'three sevens'. When a type has\n"
                 "an initializer_list constructor, choose () vs {} deliberately.\n";
}

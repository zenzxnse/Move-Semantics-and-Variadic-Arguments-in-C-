// 10_parameter_packs.cpp
//
// A variadic template takes any number of arguments through a PARAMETER PACK.
//
//   template <class... Args>   // Args: a TEMPLATE parameter pack (zero or more types)
//   void f(Args... args);      // args: a FUNCTION parameter pack (one value per type)
//
// You cannot use a pack as one value; you must EXPAND it. Expansion writes a
// PATTERN containing the pack followed by ... , and the pattern is repeated once
// per element, comma-separated. The placement of ... is the thing to get right:
//
//   args...                      ->  a, b, c
//   f(args)...                   ->  f(a), f(b), f(c)      (f called once per element)
//   f(args...)                   ->  f(a, b, c)            (f called once with all)
//   (args + 1)...                ->  (a + 1), (b + 1), (c + 1)
//   std::forward<Args>(args)...  ->  forward<A>(a), forward<B>(b), ...
//
// sizeof...(Args) or sizeof...(args) gives the element count at compile time.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/10_parameter_packs src/10_parameter_packs.cpp

#include <iostream>
#include <format>
#include <vector>
#include <string>

// sizeof... reports the pack size as a compile-time constant.
template <class... Args>
std::size_t count(const Args&...) { return sizeof...(Args); }

// "f(args)...": call a function once per element. Here we double each and collect.
int doubler(int x) { return x * 2; }

template <class... Args>
std::vector<int> double_each(Args... args) {
    return { doubler(args)... };   // doubler(a), doubler(b), doubler(c) ...
}

// "f(args...)": pass the whole pack as one call's arguments.
int sum3(int a, int b, int c) { return a + b + c; }

template <class... Args>
int forward_all_to_sum(Args... args) {
    return sum3(args...);          // sum3(a, b, c)
}

// Expansion into a braced initializer to build a container from a pack.
template <class... Args>
std::vector<int> make_vec(Args... args) {
    return { args... };
}

int main() {
    std::cout << std::format("count(1, 'x', 3.0, \"s\") = {}\n",
                             count(1, 'x', 3.0, "s"));

    auto d = double_each(1, 2, 3, 4);
    std::cout << "double_each(1,2,3,4) = ";
    for (int x : d) std::cout << x << ' ';
    std::cout << "   (f(args)... : called doubler once per element)\n";

    std::cout << std::format("forward_all_to_sum(10, 20, 30) = {}"
                             "   (f(args...) : one call with all)\n",
                             forward_all_to_sum(10, 20, 30));

    auto v = make_vec(5, 6, 7);
    std::cout << "make_vec(5,6,7) = ";
    for (int x : v) std::cout << x << ' ';
    std::cout << '\n';

    std::cout << "\nThe key distinction: f(args)... calls f per element, while\n"
                 "f(args...) calls f once with the whole pack. Same pack, the only\n"
                 "difference is where the ... goes.\n";
}

// 11_fold_expressions.cpp
//
// Fold expressions (C++17) collapse a parameter pack with a binary operator in a
// single expression, with no recursion and no base case. They are the modern
// default for combining a pack. Four shapes exist:
//
//   unary right fold   (pack op ...)          ->  a op (b op c)
//   unary left fold    (... op pack)          ->  (a op b) op c
//   binary right fold  (pack op ... op init)  ->  a op (b op (c op init))
//   binary left fold   (init op ... op pack)  ->  ((init op a) op b) op c
//
// The binary forms supply an initial value, which also makes the EMPTY pack case
// well defined. A unary fold over an empty pack is only allowed for && (gives
// true), || (gives false), and the comma operator (gives nothing).
//
// The COMMA FOLD is a special idiom: it runs a side effect once per element.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/11_fold_expressions src/11_fold_expressions.cpp

#include <iostream>
#include <format>
#include <string>

// Unary right fold: sum everything.
template <class... Args>
auto sum(Args... args) { return (args + ...); }

// Binary fold with init: also correct for an empty pack (returns 0).
template <class... Args>
auto sum_or_zero(Args... args) { return (args + ... + 0); }

// Logical folds.
template <class... Args>
bool all_true(Args... args) { return (args && ...); }
template <class... Args>
bool any_true(Args... args) { return (args || ...); }

// Comma fold: perform a side effect (printing) for each element.
template <class... Args>
void print_each(const Args&... args) {
    ((std::cout << args << ' '), ...);
    std::cout << '\n';
}

// Comma fold building a result: append each argument's string form.
template <class... Args>
std::string concat(const Args&... args) {
    std::string out;
    ((out += std::format("{}", args)), ...);
    return out;
}

int main() {
    std::cout << std::format("sum(1,2,3,4,5)        = {}\n", sum(1, 2, 3, 4, 5));
    std::cout << std::format("sum_or_zero()         = {}  (empty pack, init handles it)\n",
                             sum_or_zero());
    std::cout << std::format("all_true(true,true,false) = {}\n", all_true(true, true, false));
    std::cout << std::format("any_true(false,false,true)= {}\n", any_true(false, false, true));

    std::cout << "print_each(\"a\",1,2.5,'x') = ";
    print_each("a", 1, 2.5, 'x');

    std::cout << std::format("concat(\"id-\", 42, '-', 7) = \"{}\"\n",
                             concat("id-", 42, '-', 7));

    std::cout << "\nA fold replaces what used to require a recursive helper with a\n"
                 "base case. Reach for it whenever you COMBINE a pack into one value\n"
                 "or run one action per element.\n";
}

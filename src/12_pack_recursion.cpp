// 12_pack_recursion.cpp
//
// Fold expressions combine a pack uniformly. But sometimes you must treat the
// FIRST element differently from the rest, process types one at a time, or stop
// early. For that you peel the pack apart with recursion: split it into a head and
// a tail, handle the head, recurse on the tail.
//
// Two styles:
//   - Classic (pre-C++17): a base-case overload plus a recursive overload.
//   - Modern (C++17): one function using "if constexpr (sizeof...(rest) > 0)" so
//     the recursive branch is compiled only while the pack is non-empty. No
//     separate base case needed.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/12_pack_recursion src/12_pack_recursion.cpp

#include <iostream>
#include <format>
#include <string>

// ---- Classic style: two overloads ----
void print_classic() { std::cout << "\n"; }            // base case: nothing left

template <class First, class... Rest>
void print_classic(const First& first, const Rest&... rest) {
    std::cout << first;
    if (sizeof...(rest) > 0) std::cout << " -> ";
    print_classic(rest...);                            // recurse on the tail
}

// ---- Modern style: one function, if constexpr ----
template <class First, class... Rest>
void print_modern(const First& first, const Rest&... rest) {
    std::cout << first;
    if constexpr (sizeof...(rest) > 0) {               // compiled only if non-empty
        std::cout << ", ";
        print_modern(rest...);
    } else {
        std::cout << '\n';
    }
}

// Recursion shines when the head is special. Here: tag the FIRST argument.
template <class First, class... Rest>
void labelled(const First& first, const Rest&... rest) {
    std::cout << "  [head] " << first << '\n';
    ((std::cout << "  [tail] " << rest << '\n'), ...); // fold over the rest
}

int main() {
    std::cout << "classic recursion: ";
    print_classic(1, 2, 3, "go");

    std::cout << "modern (if constexpr): ";
    print_modern(1, 2, 3, "go");

    std::cout << "head treated differently from the tail:\n";
    labelled("first-item", "second", "third");

    std::cout << "\nUse recursion (ideally if constexpr) when elements are handled\n"
                 "positionally or one type at a time; use a fold when they are not.\n";
}

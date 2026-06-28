// 08_forwarding_references.cpp
//
// "T&&" means two different things depending on context, and the difference is the
// key to perfect forwarding.
//
//   - Non-deduced context, e.g. void f(std::string&&): a true RVALUE REFERENCE.
//     Binds only to rvalues (temporaries).
//   - Deduced context, e.g. template <class T> void f(T&& x): a FORWARDING
//     REFERENCE (also called universal reference). Binds to ANYTHING, becoming an
//     lvalue reference for lvalue arguments and an rvalue reference for rvalues.
//
// The mechanism that makes this work is REFERENCE COLLAPSING. When references stack
// up through template deduction, they collapse by one rule: "& wins".
//
//     T& &   -> T&
//     T& &&  -> T&
//     T&& &  -> T&
//     T&& && -> T&&
//
// So for a forwarding reference T&&:
//   - pass an lvalue  -> T deduces to U&  -> U& && collapses to U&  (lvalue ref)
//   - pass an rvalue  -> T deduces to U   -> U&&     stays      U&& (rvalue ref)
//
// That is why one T&& parameter adapts to both. This file demonstrates it.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/08_forwarding_references src/08_forwarding_references.cpp

#include <iostream>
#include <type_traits>
#include <string>
#include <utility>

// Report what category and reference type a forwarding reference deduced.
template <class T>
void inspect(T&& /*x*/) {
    if constexpr (std::is_lvalue_reference_v<T>)
        std::cout << "  T is an lvalue reference -> bound an LVALUE\n";
    else
        std::cout << "  T is a plain type        -> bound an RVALUE\n";
}

// A true rvalue reference parameter (NOT a forwarding reference: no deduction).
void only_rvalues(std::string&&) {
    std::cout << "  only_rvalues accepted a temporary\n";
}

int main() {
    std::string s = "named";

    std::cout << "inspect(s)            (lvalue):\n"; inspect(s);
    std::cout << "inspect(std::string{})(rvalue):\n"; inspect(std::string{});
    std::cout << "inspect(42)           (rvalue):\n"; inspect(42);

    std::cout << "\nReference collapsing made the SAME template parameter T&&\n"
                 "become an lvalue reference for s and an rvalue reference for the\n"
                 "temporaries, with no overloads written.\n\n";

    // The non-template rvalue reference is strict: lvalues are rejected.
    only_rvalues(std::string("temp"));   // OK
    // only_rvalues(s);                  // would NOT compile: s is an lvalue
    std::cout << "A non-deduced std::string&& parameter, by contrast, takes only\n"
                 "temporaries: only_rvalues(s) would fail to compile.\n";
}

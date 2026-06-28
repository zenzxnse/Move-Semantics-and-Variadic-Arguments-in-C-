// 09_perfect_forwarding.cpp
//
// Perfect forwarding passes an argument THROUGH a wrapper function to another
// function while preserving its value category: an lvalue stays an lvalue, an
// rvalue stays an rvalue, so no unnecessary copy is made and movable things stay
// movable. It needs two pieces working together:
//
//   1. A forwarding reference parameter, T&& with deduced T (file 08).
//   2. std::forward<T> on the way out, which restores the original category.
//
// Why std::forward is needed: inside the wrapper, the parameter has a NAME, so it
// is an lvalue, even when an rvalue was passed. Passing it on as-is would copy.
// std::forward<T> casts it back to an rvalue ONLY if T says it was one.
//
// std::forward is itself a small cast; this file implements it to show it is not
// magic, then uses it to build a make_unique-style factory.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/09_perfect_forwarding src/09_perfect_forwarding.cpp

#include <iostream>
#include <type_traits>
#include <string>
#include <utility>
#include <memory>

// Our own forward, identical in spirit to std::forward.
template <class T>
constexpr T&& my_forward(std::remove_reference_t<T>& x) noexcept {
    return static_cast<T&&>(x);   // reference collapsing decides lvalue vs rvalue
}

// Target overloads so we can see which category arrived.
void target(const std::string&) { std::cout << "  target(const lvalue ref): copied\n"; }
void target(std::string&&)      { std::cout << "  target(rvalue ref): moved\n"; }

// Without forwarding: x is a named lvalue, so the lvalue overload always wins.
template <class T>
void relay_bad(T&& x) { target(x); }

// With forwarding: category is preserved.
template <class T>
void relay_good(T&& x) { target(my_forward<T>(x)); }

// A make_unique-style factory: forward constructor arguments perfectly.
struct Widget {
    Widget(int n, std::string s) {
        std::cout << "  Widget(" << n << ", \"" << s << "\") built\n";
    }
};

template <class Tp, class... Args>
std::unique_ptr<Tp> my_make_unique(Args&&... args) {
    return std::unique_ptr<Tp>(new Tp(my_forward<Args>(args)...)); // forward each
}

int main() {
    std::string lv = "lvalue-string";

    std::cout << "relay_bad (no forward):\n";
    std::cout << " from lvalue:"; relay_bad(lv);
    std::cout << " from rvalue:"; relay_bad(std::string("temp")); // still copies!

    std::cout << "\nrelay_good (with forward):\n";
    std::cout << " from lvalue:"; relay_good(lv);                 // copies (correct)
    std::cout << " from rvalue:"; relay_good(std::string("temp"));// moves (correct)

    std::cout << "\nmy_make_unique forwards a pack of constructor args:\n";
    auto w = my_make_unique<Widget>(7, std::string("hi"));
    (void)w;
}

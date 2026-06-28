// 13_forwarding_packs.cpp
//
// This is where move semantics and variadic templates meet: VARIADIC PERFECT
// FORWARDING. A wrapper takes any number of arguments and passes them onward with
// each one's value category intact, so movable temporaries stay movable and
// nothing is copied unnecessarily. The shape is always:
//
//   template <class... Args>
//   ... wrapper(Args&&... args) {            // forwarding-reference pack
//       target(std::forward<Args>(args)...); // forward each element
//   }
//
// std::forward<Args>(args)... expands to forward<A0>(a0), forward<A1>(a1), ...,
// restoring each argument's original lvalue-ness or rvalue-ness. This is exactly
// how std::make_unique, std::make_shared, and emplace_back work.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/13_forwarding_packs src/13_forwarding_packs.cpp

#include <iostream>
#include <format>
#include <utility>
#include <memory>
#include <vector>
#include <string>

// A type that announces copies vs moves so forwarding is visible.
struct Tracked {
    std::string s;
    explicit Tracked(std::string x) : s(std::move(x)) {}
    Tracked(const Tracked& o) : s(o.s) { std::cout << "    COPY \"" << s << "\"\n"; }
    Tracked(Tracked&& o) noexcept : s(std::move(o.s)) { std::cout << "    MOVE\n"; }
};

struct Pair {
    Tracked a, b;
    Pair(Tracked x, Tracked y) : a(std::move(x)), b(std::move(y)) {}
};

// A make_unique-style factory using variadic perfect forwarding.
template <class T, class... Args>
std::unique_ptr<T> my_make_unique(Args&&... args) {
    return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
}

// A wrapper that forwards a pack into a vector's emplace_back.
template <class T, class Vec, class... Args>
void emplace_into(Vec& v, Args&&... args) {
    v.emplace_back(std::forward<Args>(args)...);
}

int main() {
    Tracked lvalue("kept-lvalue");

    std::cout << "my_make_unique<Pair>(lvalue, Tracked{\"temp\"}):\n";
    // lvalue is forwarded as an lvalue (copied into the parameter), the temporary
    // is forwarded as an rvalue (moved). Watch the COPY vs MOVE lines.
    auto p = my_make_unique<Pair>(lvalue, Tracked("temp"));
    (void)p;

    std::cout << "\nemplace_into a vector with a moved temporary:\n";
    std::vector<Tracked> v;
    v.reserve(2);
    emplace_into<Tracked>(v, std::string("emplaced")); // builds in place, no temporary Tracked

    std::cout << "\nForwarding preserved each category: the named lvalue was copied,\n"
                 "the temporaries were moved. This one pattern powers make_unique,\n"
                 "make_shared, emplace_back, and a thread pool's submit().\n";
}

// 04_std_move_impl.cpp
//
// std::move is the most misunderstood name in C++. It does NOT move anything. It
// is a one-line cast that turns its argument into an rvalue (an xvalue), so that
// the next operation selects the move constructor or move assignment. The actual
// stealing happens there, not in std::move.
//
// To prove it is not magic, this file implements it. The real signature is roughly:
//
//   template <class T>
//   constexpr std::remove_reference_t<T>&& move(T&& x) noexcept {
//       return static_cast<std::remove_reference_t<T>&&>(x);
//   }
//
// remove_reference_t strips any reference from T so the result type is a clean
// rvalue reference. That is the entire implementation: a static_cast.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/04_std_move_impl src/04_std_move_impl.cpp

#include <iostream>
#include <type_traits>
#include <string>
#include <utility>

// Our own move, identical in spirit to std::move.
template <class T>
constexpr std::remove_reference_t<T>&& my_move(T&& x) noexcept {
    return static_cast<std::remove_reference_t<T>&&>(x);
}

int main() {
    std::string a = "hello world, this is a heap string";

    // my_move(a) just casts; the std::string MOVE CONSTRUCTOR does the work.
    std::string b = my_move(a);

    std::cout << "b = \"" << b << "\"\n";
    std::cout << "after the move, a.size() = " << a.size()
              << " (a is valid but unspecified, commonly empty)\n";

    // "valid but unspecified" means: you may assign or destroy a, but must not
    // assume its contents. Reassigning is always fine:
    a = "reused";
    std::cout << "a after reassignment = \"" << a << "\"\n";

    // A const lvalue cannot be moved from: move silently becomes a copy, because
    // you cannot modify (and therefore cannot steal from) a const object.
    const std::string c = "i am const";
    std::string d = my_move(c);   // compiles, but COPIES, because c is const
    std::cout << "\nmoving a const: c = \"" << c << "\" still intact -> it copied\n";
    std::cout << "d = \"" << d << "\"\n";
}

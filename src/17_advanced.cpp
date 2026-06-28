// 17_advanced.cpp
//
// A short capstone of two advanced pack techniques you will meet in real code.
//
//   1. std::invoke: the one uniform way to "call any callable" (free function,
//      lambda, function object, member function, member data) with a forwarded
//      pack of arguments. Generic wrappers (std::thread, std::async, std::apply)
//      use it internally.
//
//   2. The "overloaded" idiom: inherit from a pack of lambdas and pull in all
//      their operator() via a variadic using-declaration, producing one object
//      that is callable with several different argument types. This is the
//      standard way to write an inline visitor for std::variant.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/17_advanced src/17_advanced.cpp

#include <iostream>
#include <format>
#include <functional>
#include <utility>
#include <variant>
#include <string>

// A generic "call X with these args" wrapper, forwarding everything.
template <class F, class... Args>
decltype(auto) call(F&& f, Args&&... args) {
    return std::invoke(std::forward<F>(f), std::forward<Args>(args)...);
}

int multiply(int a, int b) { return a * b; }

struct Greeter {
    std::string name;
    void hello() const { std::cout << "  hello from " << name << '\n'; }
};

// The overloaded idiom: a struct that inherits operator() from each lambda.
template <class... Ts>
struct overloaded : Ts... {
    using Ts::operator()...;   // variadic using: bring in every base's operator()
};
// Deduction guide so we can write overloaded{lambda1, lambda2, ...}.
template <class... Ts> overloaded(Ts...) -> overloaded<Ts...>;

int main() {
    std::cout << "std::invoke through a forwarding wrapper:\n";
    std::cout << std::format("  call(multiply, 6, 7) = {}\n", call(multiply, 6, 7));
    std::cout << std::format("  call(lambda, 5)      = {}\n",
                             call([](int x){ return x + 100; }, 5));

    // invoke can also call a member function on an object.
    Greeter g{"Ada"};
    call(&Greeter::hello, g);

    std::cout << "\nThe overloaded idiom as a variant visitor:\n";
    using Value = std::variant<int, double, std::string>;
    auto show = overloaded{
        [](int i)                { std::cout << "  int: "    << i << '\n'; },
        [](double d)             { std::cout << "  double: " << d << '\n'; },
        [](const std::string& s) { std::cout << "  string: " << s << '\n'; },
    };
    for (const Value& v : { Value{42}, Value{3.14}, Value{std::string("hi")} })
        std::visit(show, v);

    std::cout << "\nstd::invoke uniformly calls anything callable; the overloaded\n"
                 "idiom builds a multi-type callable from a pack of lambdas using a\n"
                 "variadic using-declaration. Both are everyday uses of packs.\n";
}

// 16_c_varargs.cpp
//
// C-style variadic functions (the "..." with <cstdarg>) are the OTHER way to take
// a variable number of arguments. They are how printf works. In C++ they are
// almost always the wrong choice, and seeing how they work shows why.
//
// A C variadic function walks its arguments at runtime with va_list / va_start /
// va_arg / va_end. The compiler does NOT check the types or the count: you tell
// va_arg what type to read, on faith, and you must know how many there are.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/16_c_varargs src/16_c_varargs.cpp

#include <iostream>
#include <format>
#include <cstdarg>

// Sum `count` ints. The caller MUST pass the right count and pass only ints.
int sum_c(int count, ...) {
    va_list ap;
    va_start(ap, count);           // start reading after the named parameter
    long total = 0;
    for (int i = 0; i < count; ++i)
        total += va_arg(ap, int);  // read the next argument AS an int, unchecked
    va_end(ap);
    return static_cast<int>(total);
}

// The safe C++ equivalent: a variadic template. Types are checked; no count.
template <class... Args>
auto sum_cpp(Args... args) { return (args + ... + 0); }

int main() {
    std::cout << std::format("sum_c(4, 10, 20, 30, 40)  = {}  (must pass count 4)\n",
                             sum_c(4, 10, 20, 30, 40));
    std::cout << std::format("sum_cpp(10, 20, 30, 40)   = {}  (no count, type-safe)\n",
                             sum_cpp(10, 20, 30, 40));

    std::cout << "\nWhy C varargs are unsafe, none of it caught by the compiler:\n"
                 "  - You must pass the count yourself; a wrong count reads garbage.\n"
                 "  - va_arg(ap, int) trusts the type; pass a double and it breaks.\n"
                 "  - Passing a non-trivial class (like std::string) is undefined.\n"
                 "  - printf(\"%d\", 3.0) compiles but is undefined behavior.\n\n"
                 "Use C varargs only to call C APIs or to be callable from C. For\n"
                 "new C++ code, use a variadic template, or std::format for output.\n";
}

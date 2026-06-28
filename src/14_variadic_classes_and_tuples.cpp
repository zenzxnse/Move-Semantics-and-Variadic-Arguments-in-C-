// 14_variadic_classes_and_tuples.cpp
//
// Parameter packs are not only for functions. A CLASS template can take a pack
// too, which is how std::tuple, std::variant, and similar heterogeneous types are
// built. This file shows a variadic class and, more importantly, how to ITERATE
// over a pack of values at runtime, which packs do not let you do directly.
//
// The trick for iteration is std::index_sequence: the library can generate the
// compile-time sequence 0, 1, ..., N-1, and expanding a pack alongside it lets you
// touch each tuple element. std::apply packages this up: it calls a function with
// all the tuple's elements unpacked as arguments.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/14_variadic_classes_and_tuples src/14_variadic_classes_and_tuples.cpp

#include <iostream>
#include <format>
#include <tuple>
#include <utility>
#include <string>

// A variadic CLASS template that stores a heterogeneous bundle of values.
template <class... Ts>
struct Bundle {
    std::tuple<Ts...> items;                      // expand the pack as tuple args
    static constexpr std::size_t size = sizeof...(Ts);
    explicit Bundle(Ts... vs) : items(std::move(vs)...) {}
};

// Print every element of a tuple using an index_sequence expansion.
template <class Tuple, std::size_t... I>
void print_tuple_impl(const Tuple& t, std::index_sequence<I...>) {
    // For indices 0,1,2,...: print get<I>(t) and a space, once per index.
    ((std::cout << std::get<I>(t) << ' '), ...);
}

template <class... Ts>
void print_tuple(const std::tuple<Ts...>& t) {
    print_tuple_impl(t, std::index_sequence_for<Ts...>{}); // 0..N-1
    std::cout << '\n';
}

// std::apply unpacks a tuple straight into a function call.
int add3(int a, int b, int c) { return a + b + c; }

int main() {
    Bundle<int, double, std::string> b(7, 3.5, std::string("hi"));
    std::cout << std::format("Bundle holds {} values of different types: ", b.size);
    print_tuple(b.items);

    // index_sequence lets us walk a heterogeneous tuple even though a pack itself
    // has no "loop". The expansion (... , I ...) visits each index in turn.
    std::tuple<const char*, int, char> t{"x", 42, 'z'};
    std::cout << "another tuple: ";
    print_tuple(t);

    // std::apply: call add3 with the three ints inside the tuple.
    std::tuple<int, int, int> nums{10, 20, 30};
    std::cout << std::format("std::apply(add3, {{10,20,30}}) = {}\n",
                             std::apply(add3, nums));

    std::cout << "\nVariadic CLASS templates store heterogeneous data (that is what\n"
                 "std::tuple is). index_sequence and std::apply are how you iterate\n"
                 "or unpack it, since a pack has no built-in loop.\n";
}

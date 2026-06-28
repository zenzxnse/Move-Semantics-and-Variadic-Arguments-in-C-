// 01_value_categories.cpp
//
// Everything about moving and forwarding rests on VALUE CATEGORIES: the
// compiler's classification of every expression. You only need the working
// distinction to start, but the full taxonomy is worth seeing once.
//
//   expression
//     |
//     +-- glvalue ("has identity", names a location)
//     |     +-- lvalue   : a normal named thing you can take the address of
//     |     +-- xvalue   : an "expiring" value, e.g. the result of std::move
//     |
//     +-- rvalue ("may be moved from")
//           +-- xvalue   : (an xvalue is BOTH glvalue and rvalue)
//           +-- prvalue  : a pure temporary, e.g. a literal or a + b
//
// The practical rule: an LVALUE is something you could still use afterward, so it
// must not be silently gutted. An RVALUE (prvalue or xvalue) is a temporary nobody
// will look at again, so its insides may be stolen. std::move does not move; it
// just produces an xvalue, i.e. it casts an lvalue into the rvalue category so the
// move overload is chosen.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/01_value_categories src/01_value_categories.cpp

#include <iostream>
#include <utility>
#include <string>

// Two overloads that report which category bound to them.
void probe(const int&)  { std::cout << "  bound to lvalue reference (an lvalue)\n"; }
void probe(int&&)       { std::cout << "  bound to rvalue reference (an rvalue)\n"; }

int  make_prvalue()       { return 7; }   // returns by value: a prvalue
int& identity(int& r)     { return r; }   // returns a reference: an lvalue

int main() {
    int x = 10;

    std::cout << "x            ->"; probe(x);              // lvalue
    std::cout << "42           ->"; probe(42);             // prvalue (rvalue)
    std::cout << "x + 1        ->"; probe(x + 1);          // prvalue (rvalue)
    std::cout << "make_prvalue()->"; probe(make_prvalue());// prvalue (rvalue)
    std::cout << "identity(x)  ->"; probe(identity(x));    // lvalue (returns int&)
    std::cout << "std::move(x) ->"; probe(std::move(x));   // xvalue (rvalue)

    // std::move(x) did NOT modify x; it only changed the expression's category.
    std::cout << "\nx is still " << x << " after std::move(x): "
                 "std::move only casts, it does not move.\n";

    // A named rvalue reference is itself an LVALUE (it has a name):
    int&& rr = 5;
    std::cout << "\nrr is a named rvalue reference; using it: ";
    probe(rr);                  // prints lvalue, because rr has a name
    std::cout << "to move from rr you must write std::move(rr): ";
    probe(std::move(rr));       // now an rvalue again
}

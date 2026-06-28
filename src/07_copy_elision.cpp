// 07_copy_elision.cpp
//
// Copy elision is the optimization that lets the compiler SKIP a copy or move
// entirely, constructing the result directly where it is needed. It is why
// returning a big object by value is cheap, and why "return std::move(local)" is
// an anti-pattern.
//
// Three things to distinguish:
//   - Guaranteed copy elision (C++17): returning a PRVALUE (an unnamed temporary)
//     is constructed directly into the destination. No copy, no move, not even an
//     accessible one. This is mandatory.
//   - NRVO (named return value optimization): returning a NAMED local may also be
//     elided. This is allowed but not guaranteed; when it does not happen, the
//     local is moved.
//   - return std::move(local): forces a move and DISABLES NRVO, so it usually
//     makes things slower, not faster. Do not do it.
//
// This file instruments a class to count copies and moves so you can see elision.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/07_copy_elision src/07_copy_elision.cpp

#include <iostream>
#include <format>
#include <utility>

struct Tracker {
    static inline int copies = 0, moves = 0;
    Tracker() = default;
    Tracker(const Tracker&) { ++copies; }
    Tracker(Tracker&&) noexcept { ++moves; }
    static void reset() { copies = moves = 0; }
    static void report(const char* what) {
        std::cout << std::format("  {:<28} copies={} moves={}\n", what, copies, moves);
    }
};

// Returns a prvalue (unnamed temporary): guaranteed elision in C++17.
Tracker make_prvalue() { return Tracker(); }

// Returns a named local: eligible for NRVO.
Tracker make_named() {
    Tracker t;
    return t;            // GOOD: compiler may elide, else moves
}

// Returns a named local with an explicit move: defeats NRVO.
// We locally silence -Wpessimizing-move because triggering it is the whole point;
// note that the compiler itself warns you against this pattern.
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpessimizing-move"
Tracker make_with_move() {
    Tracker t;
    return std::move(t); // BAD: forces a move, prevents elision
}
#pragma GCC diagnostic pop

int main() {
    std::cout << "Constructing from each style (watch copies and moves):\n\n";

    Tracker::reset();
    Tracker a = make_prvalue();
    Tracker::report("prvalue return:");      // 0 copies, 0 moves (guaranteed)

    Tracker::reset();
    Tracker b = make_named();
    Tracker::report("named local (NRVO):");  // typically 0, 0

    Tracker::reset();
    Tracker c = make_with_move();
    Tracker::report("return std::move(t):"); // 0 copies, 1 move (elision defeated)

    std::cout << "\nThe first two cost nothing. Adding std::move to the return\n"
                 "introduced a move that the compiler would otherwise have removed.\n"
                 "(g++ even warns: -Wpessimizing-move, 'remove std::move call'.)\n"
                 "Lesson: return the local plainly; never wrap a return in std::move.\n";

    (void)a; (void)b; (void)c;
}

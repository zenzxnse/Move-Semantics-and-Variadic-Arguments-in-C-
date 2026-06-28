// 05_noexcept_moves.cpp
//
// One word, noexcept, decides whether your fast moves are actually used. When a
// std::vector grows, it must relocate its elements to a bigger buffer. It will
// MOVE them only if their move constructor is noexcept; otherwise it COPIES them,
// to preserve its "strong exception guarantee" (if a move threw halfway, the
// vector could not roll back, but a copy leaves the original intact).
//
// So a move constructor that forgets noexcept is silently downgraded to a copy
// inside every vector reallocation. This file shows both cases side by side.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/05_noexcept_moves src/05_noexcept_moves.cpp

#include <iostream>
#include <format>
#include <vector>
#include <string>

// Move constructor IS noexcept: vector will move on reallocation.
struct GoodMove {
    std::string s;
    explicit GoodMove(std::string x) : s(std::move(x)) {}
    GoodMove(const GoodMove& o) : s(o.s) { ++copies; }
    GoodMove(GoodMove&& o) noexcept : s(std::move(o.s)) { ++moves; }
    static inline int copies = 0, moves = 0;
};

// Move constructor is NOT noexcept: vector will copy on reallocation instead.
struct BadMove {
    std::string s;
    explicit BadMove(std::string x) : s(std::move(x)) {}
    BadMove(const BadMove& o) : s(o.s) { ++copies; }
    BadMove(BadMove&& o) /* no noexcept */ : s(std::move(o.s)) { ++moves; }
    static inline int copies = 0, moves = 0;
};

template <class T>
void grow() {
    std::vector<T> v;
    // Force several reallocations by pushing without reserving.
    for (int i = 0; i < 8; ++i)
        v.push_back(T(std::string("element ") + std::to_string(i)));
}

int main() {
    grow<GoodMove>();
    grow<BadMove>();

    std::cout << std::format(
        "GoodMove (move ctor noexcept):  {} moves, {} copies during reallocations\n",
        GoodMove::moves, GoodMove::copies);
    std::cout << std::format(
        "BadMove  (move ctor throwing):  {} moves, {} copies during reallocations\n",
        BadMove::moves, BadMove::copies);

    std::cout << "\nSame class, same usage. The only difference is the word noexcept,\n"
                 "yet BadMove copies its elements on every growth instead of moving.\n"
                 "Always mark move operations noexcept.\n";
}

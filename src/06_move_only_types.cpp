// 06_move_only_types.cpp
//
// Some resources cannot or should not be copied: a unique ownership of heap
// memory, an open file, a running thread, a network socket. For these, copying
// makes no sense (who owns the one underlying thing?), so the type is made
// MOVE-ONLY: its copy operations are deleted, its move operations transfer
// ownership. std::unique_ptr, std::thread, std::fstream, and std::future are all
// move-only.
//
// You make a type move-only by =delete-ing the copy operations and providing (or
// defaulting) the move operations. This file builds a tiny move-only owner and
// shows what the compiler allows and forbids.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/06_move_only_types src/06_move_only_types.cpp

#include <iostream>
#include <format>
#include <utility>
#include <memory>
#include <vector>

// A minimal unique owner of one heap int (a stand-in for unique_ptr<int>).
class UniqueInt {
    int* p_;
public:
    explicit UniqueInt(int v) : p_(new int(v)) {}
    ~UniqueInt() { delete p_; }

    UniqueInt(const UniqueInt&)            = delete;  // no copying
    UniqueInt& operator=(const UniqueInt&) = delete;  // no copy-assign

    UniqueInt(UniqueInt&& o) noexcept : p_(o.p_) { o.p_ = nullptr; }  // move: steal
    UniqueInt& operator=(UniqueInt&& o) noexcept {
        if (this != &o) { delete p_; p_ = o.p_; o.p_ = nullptr; }
        return *this;
    }

    bool has_value() const { return p_ != nullptr; }
    int  value() const { return *p_; }
};

UniqueInt make(int v) { return UniqueInt(v); } // returned by move (or elided)

int main() {
    UniqueInt a(42);
    std::cout << std::format("a holds {}\n", a.value());

    // UniqueInt b = a;            // would NOT compile: copy constructor is deleted.
    UniqueInt b = std::move(a);    // OK: ownership moves from a to b
    std::cout << std::format("after move: b holds {}, a.has_value()={}\n",
                             b.value(), a.has_value());

    // Move-only types live happily in containers, which move elements around.
    std::vector<UniqueInt> v;
    v.push_back(make(1));
    v.push_back(make(2));
    v.push_back(std::move(b));      // must move, cannot copy, into the vector
    std::cout << "vector of move-only values:";
    for (const auto& u : v) std::cout << ' ' << u.value();
    std::cout << '\n';

    // The real thing behaves identically:
    std::unique_ptr<int> p = std::make_unique<int>(7);
    std::unique_ptr<int> q = std::move(p); // unique_ptr is move-only too
    std::cout << std::format("\nstd::unique_ptr: q={}, p is {}\n",
                             *q, p ? "set" : "null");
}

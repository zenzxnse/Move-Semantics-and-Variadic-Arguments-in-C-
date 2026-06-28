// 03_rule_of_five.cpp
//
// The special member functions are: destructor, copy constructor, copy
// assignment, move constructor, move assignment. The "rules" tell you how many to
// write.
//
//   Rule of Three (C++98): if you need a custom destructor, copy ctor, OR copy
//     assignment, you almost certainly need all three, because the class manages a
//     raw resource.
//
//   Rule of Five (C++11): once moves exist, the trio becomes five. If you write
//     any one, consider all five, because declaring some of them stops the
//     compiler from generating the others.
//
//   Rule of Zero (the goal): if every member manages its own resource (string,
//     vector, unique_ptr), write NONE of the five. The defaults are all correct.
//
// This file shows a full Rule-of-Five class that owns a raw int[] buffer, and a
// Rule-of-Zero class that owns the same data through std::vector and writes nothing.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/03_rule_of_five src/03_rule_of_five.cpp

#include <iostream>
#include <format>
#include <algorithm>
#include <vector>
#include <string>

// ---- Rule of Five: manual ownership of a raw resource ----
class Buffer {
    std::size_t size_;
    int* data_;
public:
    explicit Buffer(std::size_t n) : size_(n), data_(new int[n]{}) {}

    ~Buffer() { delete[] data_; }                                   // 1 destructor

    Buffer(const Buffer& o) : size_(o.size_), data_(new int[o.size_]) { // 2 copy ctor
        std::copy(o.data_, o.data_ + size_, data_);
    }
    Buffer& operator=(const Buffer& o) {                            // 3 copy assign
        if (this != &o) { Buffer tmp(o); swap(tmp); }               // copy-and-swap
        return *this;
    }
    Buffer(Buffer&& o) noexcept : size_(o.size_), data_(o.data_) {  // 4 move ctor
        o.size_ = 0;
        o.data_ = nullptr;        // leave o empty but valid
    }
    Buffer& operator=(Buffer&& o) noexcept {                        // 5 move assign
        if (this != &o) {
            delete[] data_;
            size_ = o.size_; data_ = o.data_;
            o.size_ = 0; o.data_ = nullptr;
        }
        return *this;
    }
    void swap(Buffer& o) noexcept {
        std::swap(size_, o.size_);
        std::swap(data_, o.data_);
    }
    std::size_t size() const { return size_; }
    void set(std::size_t i, int v) { data_[i] = v; }
    int  get(std::size_t i) const  { return data_[i]; }
};

// ---- Rule of Zero: the SAME ownership, but delegated to std::vector ----
class BufferZero {
    std::vector<int> data_;       // manages its own buffer, copy and move included
public:
    explicit BufferZero(std::size_t n) : data_(n) {}
    // No destructor, no copy, no move written: the compiler defaults are correct.
    std::size_t size() const { return data_.size(); }
};

int main() {
    std::cout << "Rule of Five (manual raw buffer):\n";
    Buffer a(4);
    a.set(0, 100);
    Buffer b = a;                 // copy ctor: independent buffer
    b.set(0, 999);
    std::cout << std::format("  a[0]={} b[0]={} (copy is independent)\n", a.get(0), b.get(0));

    Buffer c = std::move(a);      // move ctor: c takes a's buffer
    std::cout << std::format("  after move, c.size()={} a.size()={} (a emptied)\n",
                             c.size(), a.size());

    std::cout << "\nRule of Zero (vector-backed): write none of the five.\n";
    BufferZero z(8);
    BufferZero z2 = z;            // compiler-generated copy: correct automatically
    std::cout << std::format("  z.size()={} z2.size()={} (defaults just work)\n",
                             z.size(), z2.size());

    std::cout << "\nGeneration rules to remember:\n"
                 "  - Declaring a destructor or any copy op suppresses the implicit\n"
                 "    MOVE operations (you silently fall back to copying).\n"
                 "  - Declaring a move op deletes the implicit COPY operations.\n"
                 "  - Use =default to ask for the compiler's version explicitly,\n"
                 "    and =delete to forbid an operation.\n";
}

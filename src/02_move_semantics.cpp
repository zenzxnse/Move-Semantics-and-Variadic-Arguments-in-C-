// 02_move_semantics.cpp
//
// Move semantics lets one object TAKE OVER another's resource (a heap buffer, a
// file handle) instead of deep-copying it. Copying a million-element vector
// duplicates a million elements; moving it hands over a pointer. When the source
// is a temporary about to die, copying is pure waste, and moving is the fix.
//
// A class opts in by providing a MOVE CONSTRUCTOR and MOVE ASSIGNMENT that take an
// rvalue reference (T&&), steal the source's resource, and leave the source empty
// but valid. The compiler calls them automatically when the source is an rvalue
// (a temporary, or something you marked with std::move).
//
// This file instruments a class so you can SEE which operation runs.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/02_move_semantics src/02_move_semantics.cpp

#include <iostream>
#include <utility>
#include <vector>
#include <string>

// A noisy resource-owning class: it announces every special operation.
class Noisy {
    std::string name_;
public:
    explicit Noisy(std::string n) : name_(std::move(n)) {
        std::cout << "  construct " << name_ << '\n';
    }
    Noisy(const Noisy& o) : name_(o.name_) {
        std::cout << "  COPY " << name_ << " (expensive)\n";
    }
    Noisy(Noisy&& o) noexcept : name_(std::move(o.name_)) {
        std::cout << "  MOVE " << name_ << " (cheap)\n";
    }
    Noisy& operator=(const Noisy& o) {
        name_ = o.name_;
        std::cout << "  copy-assign " << name_ << '\n';
        return *this;
    }
    Noisy& operator=(Noisy&& o) noexcept {
        name_ = std::move(o.name_);
        std::cout << "  move-assign " << name_ << '\n';
        return *this;
    }
};

int main() {
    std::cout << "Create a, b:\n";
    Noisy a("a");
    Noisy b("b");

    std::cout << "\nNoisy c = a;        // a is an lvalue -> copy\n";
    Noisy c = a;

    std::cout << "\nNoisy d = std::move(a); // a marked movable -> move\n";
    Noisy d = std::move(a);

    std::cout << "\nNoisy e = Noisy(\"temp\"); // a temporary -> move (often elided too)\n";
    Noisy e = Noisy("temp");

    std::cout << "\nPushing into a vector:\n";
    std::vector<Noisy> v;
    v.reserve(2); // avoid reallocation noise so we see push behavior clearly
    Noisy f("f");
    std::cout << "v.push_back(f);            // lvalue -> copy\n";
    v.push_back(f);
    std::cout << "v.push_back(std::move(f)); // rvalue -> move\n";
    v.push_back(std::move(f));
}

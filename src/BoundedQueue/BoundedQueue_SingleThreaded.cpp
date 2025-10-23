// ============================================================
// File: BoundedQueue_SingleThreaded.cpp
// Author: Daivik Purani
// Description:
//   Single-threaded bounded queue of ints (no blocking).
//   - Demonstrates core data-structure and capacity logic only.
//   - Use as a baseline to reason about correctness before adding threads.
//   - To convert to a template: replace `int` with `T`, move code into
//     `template <typename T> class BoundedQueue { ... };` and update functions.
//
// Build:
//   g++ -std=c++17 BoundedQueue_SingleThreaded.cpp -o single && ./single
// ============================================================

#include <iostream>
#include <queue>
#include <stdexcept>

class BoundedQueue {
    std::queue<int> q;
    size_t cap;

public:
    explicit BoundedQueue(size_t capacity) : cap(capacity) {}

    bool enqueue(int x) {
        if (q.size() == cap) return false; // no blocking in single-threaded baseline
        q.push(x);
        return true;
    }

    bool dequeue(int& out) {
        if (q.empty()) return false;
        out = q.front();
        q.pop();
        return true;
    }

    size_t size() const { return q.size(); }
    size_t capacity() const { return cap; }
};

int main() {
    BoundedQueue bq(3);
    std::cout << std::boolalpha;
    std::cout << "push 1: " << bq.enqueue(1) << "\n";
    std::cout << "push 2: " << bq.enqueue(2) << "\n";
    std::cout << "push 3: " << bq.enqueue(3) << "\n";
    std::cout << "push 4 (should fail): " << bq.enqueue(4) << "\n";
    int v;
    bq.dequeue(v); std::cout << "pop -> " << v << "\n";
    bq.dequeue(v); std::cout << "pop -> " << v << "\n";
    bq.dequeue(v); std::cout << "pop -> " << v << "\n";
    std::cout << "pop empty (fail): " << bq.dequeue(v) << "\n";
    return 0;
}

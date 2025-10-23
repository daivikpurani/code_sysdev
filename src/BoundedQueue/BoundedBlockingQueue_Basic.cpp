// ============================================================
// File: BoundedBlockingQueue_Basic.cpp
// Author: Daivik Purani
// Description:
//   Thread-safe bounded blocking queue for ints using mutex + condition variables.
//   - Producers block when the queue is full; consumers block when empty.
//   - Uses two CVs: not_full and not_empty; guards with a single mutex.
//   - Correct, simple, and interview-standard.
//
// Template conversion:
//   Replace `int` with `T` and turn the class into `template <typename T> class ...`.
//
// Build/Run:
//   g++ -std=c++17 -pthread BoundedBlockingQueue_Basic.cpp -o basic && ./basic
// ============================================================

#include <iostream>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <vector>

class BoundedBlockingQueue {
    std::queue<int> q;
    size_t cap;
    std::mutex m;
    std::condition_variable not_full, not_empty;

public:
    explicit BoundedBlockingQueue(size_t capacity) : cap(capacity) {}

    void enqueue(int x) {
        std::unique_lock<std::mutex> lock(m);
        not_full.wait(lock, [&]{ return q.size() < cap; });   // block while full
        q.push(x);
        lock.unlock();                // reduce contention window before notify
        not_empty.notify_one();       // wake one consumer
    }

    int dequeue() {
        std::unique_lock<std::mutex> lock(m);
        not_empty.wait(lock, [&]{ return !q.empty(); });      // block while empty
        int v = q.front();
        q.pop();
        lock.unlock();
        not_full.notify_one();        // wake one producer
        return v;
    }

    size_t size() {
        std::lock_guard<std::mutex> lock(m);
        return q.size();
    }
};

int main() {
    BoundedBlockingQueue bq(3);
    std::vector<std::thread> threads;

    // Producer
    threads.emplace_back([&]{
        for (int i = 1; i <= 10; ++i) {
            bq.enqueue(i);
            std::cout << "Produced " << i << "\n";
        }
    });

    // Consumer
    threads.emplace_back([&]{
        for (int i = 1; i <= 10; ++i) {
            int v = bq.dequeue();
            std::cout << "Consumed " << v << "\n";
        }
    });

    for (auto& t : threads) t.join();
    std::cout << "Done (basic)\n";
    return 0;
}

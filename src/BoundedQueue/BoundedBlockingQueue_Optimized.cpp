// ============================================================
// File: BoundedBlockingQueue_Optimized.cpp
// Author: Daivik Purani
// Description:
//   Optimized blocking queue for ints focusing on wake-ups and contention.
//   - Uses `while` predicates to handle spurious wakeups.
//   - Notifies after unlocking to reduce convoying.
//   - Adds try_enqueue / try_dequeue for non-blocking fast paths.
//   - Still the canonical mutex + two CVs design.
//
// Template conversion:
//   Replace `int` with `T` and make class templated.
//
// Build/Run:
//   g++ -std=c++17 -pthread BoundedBlockingQueue_Optimized.cpp -o opt && ./opt
// ============================================================

#include <iostream>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <vector>
#include <chrono>

class BoundedBlockingQueue {
    std::queue<int> q;
    size_t cap;
    std::mutex m;
    std::condition_variable not_full, not_empty;

public:
    explicit BoundedBlockingQueue(size_t capacity) : cap(capacity) {}

    // Non-blocking attempt to enqueue; returns false if full
    bool try_enqueue(int x) {
        std::unique_lock<std::mutex> lock(m, std::try_to_lock);
        if (!lock.owns_lock() || q.size() == cap) return false;
        q.push(x);
        lock.unlock();
        not_empty.notify_one();
        return true;
    }

    // Non-blocking attempt to dequeue; returns false if empty
    bool try_dequeue(int& out) {
        std::unique_lock<std::mutex> lock(m, std::try_to_lock);
        if (!lock.owns_lock() || q.empty()) return false;
        out = q.front();
        q.pop();
        lock.unlock();
        not_full.notify_one();
        return true;
    }

    // Blocking versions
    void enqueue(int x) {
        std::unique_lock<std::mutex> lock(m);
        while (q.size() == cap) not_full.wait(lock);
        q.push(x);
        lock.unlock();
        not_empty.notify_one();
    }

    int dequeue() {
        std::unique_lock<std::mutex> lock(m);
        while (q.empty()) not_empty.wait(lock);
        int v = q.front();
        q.pop();
        lock.unlock();
        not_full.notify_one();
        return v;
    }
};

int main() {
    BoundedBlockingQueue bq(2);
    std::vector<std::thread> threads;

    threads.emplace_back([&]{
        for (int i = 1; i <= 6; ++i) {
            if (!bq.try_enqueue(i)) {
                bq.enqueue(i); // fall back to blocking
            }
            std::cout << "Produced " << i << "\n";
        }
    });

    threads.emplace_back([&]{
        for (int i = 1; i <= 6; ++i) {
            int v;
            if (!bq.try_dequeue(v)) {
                v = bq.dequeue();
            }
            std::cout << "Consumed " << v << "\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
    });

    for (auto& t : threads) t.join();
    std::cout << "Done (optimized)\n";
    return 0;
}

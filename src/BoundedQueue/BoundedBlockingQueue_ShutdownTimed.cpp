// ============================================================
// File: BoundedBlockingQueue_ShutdownTimed.cpp
// Author: Daivik Purani
// Description:
//   Bounded blocking queue with graceful shutdown and timed waits.
//   - enqueue() and dequeue() honor shutdown signal.
//   - dequeue_for() waits up to a timeout and returns false on timeout.
//   - Useful in services that must stop consumers/producers cleanly.
//
// Template conversion:
//   Replace `int` with `T` and make the class templated.
//
// Build/Run:
//   g++ -std=c++17 -pthread BoundedBlockingQueue_ShutdownTimed.cpp -o timed && ./timed
// ============================================================

#include <iostream>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <vector>
#include <chrono>
#include <atomic>

class BoundedBlockingQueue {
    std::queue<int> q;
    size_t cap;
    std::mutex m;
    std::condition_variable not_full, not_empty;
    std::atomic<bool> closed{false};

public:
    explicit BoundedBlockingQueue(size_t capacity) : cap(capacity) {}

    void close() {
        closed.store(true, std::memory_order_release);
        not_full.notify_all();
        not_empty.notify_all();
    }

    bool enqueue(int x) {
        std::unique_lock<std::mutex> lock(m);
        not_full.wait(lock, [&]{ return q.size() < cap || closed.load(); });
        if (closed.load()) return false; // reject new work after close
        q.push(x);
        lock.unlock();
        not_empty.notify_one();
        return true;
    }

    bool dequeue(int& out) {
        std::unique_lock<std::mutex> lock(m);
        not_empty.wait(lock, [&]{ return !q.empty() || closed.load(); });
        if (q.empty()) return false; // closed and empty
        out = q.front();
        q.pop();
        lock.unlock();
        not_full.notify_one();
        return true;
    }

    template <class Rep, class Period>
    bool dequeue_for(int& out, const std::chrono::duration<Rep, Period>& d) {
        std::unique_lock<std::mutex> lock(m);
        if (!not_empty.wait_for(lock, d, [&]{ return !q.empty() || closed.load(); })) {
            return false; // timeout
        }
        if (q.empty()) return false; // closed and empty
        out = q.front();
        q.pop();
        lock.unlock();
        not_full.notify_one();
        return true;
    }
};

int main() {
    BoundedBlockingQueue bq(2);
    std::thread producer([&]{
        for (int i = 1; i <= 5; ++i) {
            if (!bq.enqueue(i)) break;
            std::cout << "Produced " << i << "\n";
        }
        bq.close();
    });

    std::thread consumer([&]{
        int v;
        while (bq.dequeue_for(v, std::chrono::milliseconds(150))) {
            std::cout << "Consumed " << v << "\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        std::cout << "Consumer exiting (closed/timeout)\n";
    });

    producer.join();
    consumer.join();
    std::cout << "Done (shutdown + timed)\n";
    return 0;
}

// ============================================================
// File: BoundedBlockingQueue_Semaphore.cpp
// Author: Daivik Purani
// Description:
//   Bounded blocking queue implemented with counting semaphores (C++20).
//   - Two semaphores: `slots` (free capacity) and `items` (available items).
//   - Mutex protects only the underlying queue structure.
//   - Clean separation of coordination (semaphores) and data (mutex).
//
// Note:
//   Requires C++20 for <semaphore>. If unavailable, skip this variant.
//   Build: g++ -std=c++20 -pthread BoundedBlockingQueue_Semaphore.cpp -o sem && ./sem
//
// Template conversion:
//   Replace `int` with `T` and template the class.
//
// ============================================================

#include <iostream>
#include <queue>
#include <mutex>
#include <thread>
#include <vector>
#include <chrono>
#include <semaphore>   // C++20

using namespace std;

class BoundedBlockingQueue {
    std::queue<int> q;
    std::mutex m;
    std::counting_semaphore<> slots;
    std::counting_semaphore<> items;

public:
    explicit BoundedBlockingQueue(size_t capacity)
        : slots(static_cast<std::ptrdiff_t>(capacity)),
          items(0) {}

    void enqueue(int x) {
        slots.acquire(); // wait for a free slot
        {
            std::lock_guard<std::mutex> lock(m);
            q.push(x);
        }
        items.release(); // signal an available item
    }

    int dequeue() {
        items.acquire(); // wait for item
        int v;
        {
            std::lock_guard<std::mutex> lock(m);
            v = q.front();
            q.pop();
        }
        slots.release(); // one more free slot
        return v;
    }
};

int main() {
    BoundedBlockingQueue bq(3);
    std::vector<std::thread> th;

    th.emplace_back([&]{
        for (int i = 1; i <= 8; ++i) {
            bq.enqueue(i);
            std::cout << "Produced " << i << "\n";
        }
    });

    th.emplace_back([&]{
        for (int i = 1; i <= 8; ++i) {
            int v = bq.dequeue();
            std::cout << "Consumed " << v << "\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(80));
        }
    });

    for (auto& t : th) t.join();
    std::cout << "Done (semaphore)\n";
    return 0;
}

/*
Implement a thread-safe bounded blocking queue that has the following methods:

    BoundedBlockingQueue(int capacity) The constructor initializes the queue with a maximum
capacity.

    void enqueue(int element) Adds an element to the front of the queue. If the queue is full, the
calling thread is blocked until the queue is no longer full.

    int dequeue() Removes and returns the element at the rear of the queue. If the queue is empty,
the calling thread is blocked until the queue is no longer empty.

    int size() Returns the number of elements currently in the queue.

Your implementation will be tested using multiple threads and concurrent calls to enqueue and
dequeue.

The enqueue and dequeue methods need to be thread-safe.


*/

#include <condition_variable>
#include <functional>
#include <iostream>
#include <mutex>
#include <optional>
#include <queue>
#include <shared_mutex>
#include <thread>
#include <unordered_map>
#include <vector>

using namespace std;

class BoundedBlockingQueue {
   private:
    queue<int> q;
    int currentSize;
    int capacity;

    mutex mtx;
    condition_variable not_full;
    condition_variable not_empty;

    bool closed = false;

   public:
    BoundedBlockingQueue(const int capacity) {
        this->capacity = capacity;
        this->currentSize = 0;
    }

    void enque(const int value) {
        unique_lock<mutex> lock(mtx);
        not_full.wait(lock, [&] { return closed || q.size() < capacity; });

        if (closed == true)  // throw exception
            return;

        q.push(value);
        not_empty.notify_one();

        return;
    }

    int deque() {
        unique_lock<mutex> lock(mtx);
        not_empty.wait(lock, [&] { return closed || !q.empty(); });

        if (q.empty() and closed == true) return -1;

        int val = q.front();
        q.pop();
        not_full.notify_one();
        return val;
    }

    void close() {
        unique_lock<mutex> lock(mtx);
        closed = true;
        not_full.notify_all();
        not_empty.notify_all();
    }

    size_t size() {
        lock_guard<mutex> lock(mtx);
        return q.size();
    }
};

int main() {
    vector<thread> threads;
    BoundedBlockingQueue q = BoundedBlockingQueue(10);
    for (int i = 0; i < 10; i++) {
        // thread t = thread();
        threads.emplace_back([&q, i]() { q.enque(i + 1); });
    }

    for (int i = 0; i < 10; i++) {
        threads.emplace_back([&q]() {
            int val = q.deque();
            cout << "Dequeued: " << val << endl;
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    return 0;
}

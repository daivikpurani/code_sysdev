#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <chrono>

using namespace std;

// Base Lock interface
class Lock {
public:
    virtual void lock() = 0;
    virtual void unlock() = 0;
    virtual ~Lock() = default;
};

// ReentrantLock implementation
class ReentrantLock : public Lock {
private:
    mutex mtx;
    thread::id owner;
    int count = 0;
    
public:
    void lock() override {
        thread::id current = this_thread::get_id();
        if (owner == current) {
            count++;
        } else {
            mtx.lock();
            owner = current;
            count = 1;
        }
    }
    
    void unlock() override {
        thread::id current = this_thread::get_id();
        if (owner == current) {
            count--;
            if (count == 0) {
                owner = thread::id{};
                mtx.unlock();
            }
        }
    }
};

// Function that takes a Lock reference
void workerFunction(Lock& lock) {
    lock.lock();
    cout << "Thread " << this_thread::get_id() << " acquired lock" << endl;
    this_thread::sleep_for(chrono::milliseconds(100));
    lock.unlock();
    cout << "Thread " << this_thread::get_id() << " released lock" << endl;
}

int main() {
    ReentrantLock reentrantLock;
    vector<thread> threads;
    
    // CORRECT WAYS to create threads:
    
    // Method 1: Using std::ref to pass by reference
    cout << "Method 1: Using std::ref" << endl;
    threads.emplace_back(workerFunction, std::ref(reentrantLock));
    
    // Method 2: Using lambda to capture by reference
    cout << "Method 2: Using lambda" << endl;
    threads.emplace_back([&reentrantLock]() {
        workerFunction(reentrantLock);
    });
    
    // Method 3: Using std::ref with thread constructor
    cout << "Method 3: Direct std::ref" << endl;
    threads.emplace_back(workerFunction, ref(reentrantLock));
    
    // Wait for all threads to complete
    for (auto& t : threads) {
        t.join();
    }
    
    cout << "All threads completed successfully!" << endl;
    
    return 0;
}

/*
EXPLANATION OF THE ERROR:

The original error occurred because:

1. workerFunction expects Lock& (a reference to Lock)
2. ReentrantLock is a concrete object (not a reference)
3. std::thread constructor tries to copy the ReentrantLock object
4. This creates a type mismatch: Lock& vs ReentrantLock

SOLUTIONS:

1. std::ref(reentrantLock) - Wraps the object in a reference_wrapper
2. Lambda capture [&reentrantLock] - Captures by reference
3. Pass the address: &reentrantLock (if function takes Lock*)

The key insight is that std::thread constructor needs to know how to pass
arguments to the function. When you pass a reference, you need to use std::ref
to tell the thread constructor to pass by reference rather than by value.
*/

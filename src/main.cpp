#include <iostream>
#include <queue>
#include <mutex>
#include <condition_variable>

#include "test_requestTracker.cpp"
#include "interview_utils.h"
using namespace std;


class BoundedQueue {
    private: 
        queue<int> q;
        mutex mtx;
        int _capacity;
        condition_variable notEmpty;
        condition_variable notFull;
        int slotsAvailable;
        int filledSlots;

    public:
    BoundedQueue(const int capacity){
        // start a queue with fixed capacity
        this->_capacity = capacity;
        this->slotsAvailable = _capacity;
        this->filledSlots = 0;
    
    };

    void enqueue(int element) {
        // block if the capacity has been reached
        unique_lock<mutex> lock(mtx);
        notFull.wait(lock, [&] {return slotsAvailable > 0;});
        q.push(element);

        cout << element;
        slotsAvailable--;
        filledSlots++;
        notEmpty.notify_one();

        // if not block the quueue

            // insert the element
        return;
    };
    
    int dequeue() {
        // block if the queue is empty
        unique_lock<mutex> lock(mtx);
        notEmpty.wait(lock, [&] {return filledSlots > 0;});

        int val = q.front();
        q.pop();
        
        slotsAvailable++;
        filledSlots--;
        notFull.notify_one();
        // if not remove a node from the tail
        cout << val;
        return val;
    }
    
    int size() {
        // maintain a running counter of the current size of q
        lock_guard<mutex> lock(mtx);
        return q.size();
};


};

int main() {
    cout << "=== C++ Interview Practice ===" << endl;
    
    BoundedQueue q(10);
    vector<thread> threads;

    for(int i=0;i<5;i++){
        threads.emplace_back(&BoundedQueue::enqueue, &q, 10);
    }

    for(int i=0;i<5;i++){
        threads.emplace_back(&BoundedQueue::dequeue, &q, 10);
    }

    for(auto& t: threads){
        t.join();
    }
    

    return 0;
}
/*

BoundedBlockingQueue(int capacity)
void enqueue(int element)
int dequeue()
int size()"
*/
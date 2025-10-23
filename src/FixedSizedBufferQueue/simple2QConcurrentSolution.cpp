#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <vector>
using namespace std;

class DualQueue {
    vector<int> buf;
    int n;

    int front1, rear1;   // Q1 indices
    int front2, rear2;   // Q2 indices

    mutex mtx;
    condition_variable notFull, notEmpty1, notEmpty2;

    bool isFull() const  { return rear1 + 1 == rear2; }
    bool empty1() const  { return front1 > rear1; }
    bool empty2() const  { return front2 < rear2; }

public:
    DualQueue(int cap)
        : buf(cap), n(cap),
          front1(0), rear1(-1),
          front2(cap - 1), rear2(cap) {}

    void enqueue1(int val) {
        unique_lock<mutex> lock(mtx);
        notFull.wait(lock, [&]{ return !isFull(); });
        buf[++rear1] = val;
        notEmpty1.notify_one();
    }

    void enqueue2(int val) {
        unique_lock<mutex> lock(mtx);
        notFull.wait(lock, [&]{ return !isFull(); });
        buf[--rear2] = val;
        notEmpty2.notify_one();
    }

    int dequeue1() {
        unique_lock<mutex> lock(mtx);
        notEmpty1.wait(lock, [&]{ return !empty1(); });
        int val = buf[front1++];
        notFull.notify_one();
        return val;
    }

    int dequeue2() {
        unique_lock<mutex> lock(mtx);
        notEmpty2.wait(lock, [&]{ return !empty2(); });
        int val = buf[front2--];
        notFull.notify_one();
        return val;
    }
};

// quick test
int main() {
    DualQueue dq(10);

    thread p1([&]{ for(int i=0;i<5;++i){ dq.enqueue1(i); cout<<"Q1 enq "<<i<<endl; }});
    thread p2([&]{ for(int i=10;i<15;++i){ dq.enqueue2(i); cout<<"Q2 enq "<<i<<endl; }});

    thread c1([&]{ for(int i=0;i<5;++i){ cout<<"Q1 deq "<<dq.dequeue1()<<endl; }});
    thread c2([&]{ for(int i=0;i<5;++i){ cout<<"Q2 deq "<<dq.dequeue2()<<endl; }});

    p1.join(); p2.join(); c1.join(); c2.join();
}

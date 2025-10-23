// ============================================================
// File: DualQueue_V2_MutexCV.cpp
// Description:
//   Thread-safe dual-queue using a single bounded circular buffer of std::string.
//   Producers block when full; consumers block when empty.
// Type note: to change payload type, replace `std::string` accordingly.
// Build: g++ -std=c++17 -pthread DualQueue_V2_MutexCV.cpp -o dual_v2 && ./dual_v2
// ============================================================
#include <iostream>
#include <vector>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <string>

enum class Pri{High,Low};
struct Item{ std::string value; Pri pri; };

class DualQueue {
    std::vector<Item> buf; size_t cap, head=0, tail=0, count=0;
    std::mutex m; std::condition_variable not_full, not_empty;
public:
    explicit DualQueue(size_t c): buf(c), cap(c) {}
    void enqueueHigh(const std::string& s){ enqueue(s,Pri::High); }
    void enqueueLow (const std::string& s){ enqueue(s,Pri::Low ); }
    void enqueue(const std::string& s, Pri p){
        std::unique_lock<std::mutex> lock(m);
        not_full.wait(lock,[&]{return count<cap;});
        buf[tail]=Item{s,p}; tail=(tail+1)%cap; count++;
        lock.unlock(); not_empty.notify_one();
    }
    Item dequeue(){
        std::unique_lock<std::mutex> lock(m);
        not_empty.wait(lock,[&]{return count>0;});
        Item it=buf[head]; head=(head+1)%cap; count--;
        lock.unlock(); not_full.notify_one();
        return it;
    }
};

int main(){
    DualQueue q(6);
    std::thread p1([&]{ q.enqueueHigh("H1"); q.enqueueHigh("H2"); q.enqueueHigh("H3"); });
    std::thread p2([&]{ q.enqueueLow("L1"); q.enqueueLow("L2"); });
    std::thread c ([&]{ for(int i=0;i<5;i++){ auto it=q.dequeue();
        std::cout<<"consumed "<<it.value<<" pri="<<(it.pri==Pri::High?"H":"L")<<"\n"; }});
    p1.join(); p2.join(); c.join();
    return 0;
}

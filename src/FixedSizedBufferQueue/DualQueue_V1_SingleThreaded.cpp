// ============================================================
// File: DualQueue_V1_SingleThreaded.cpp
// Description:
//   Single-threaded dual-queue sharing a circular buffer of std::string.
//   Correctness baseline without concurrency.
// Type note: replace `std::string` with your own payload type if needed.
// Build: g++ -std=c++17 DualQueue_V1_SingleThreaded.cpp -o dual_v1 && ./dual_v1
// ============================================================
#include <iostream>
#include <vector>
#include <optional>
#include <string>

enum class Pri { High, Low };

struct Item { std::string value; Pri pri; };

class DualQueue {
    std::vector<Item> buf;
    size_t cap, head=0, tail=0, count=0;
public:
    explicit DualQueue(size_t c): buf(c), cap(c) {}
    bool enqueueHigh(const std::string& s){ return enqueue(s, Pri::High); }
    bool enqueueLow (const std::string& s){ return enqueue(s, Pri::Low ); }
    bool enqueue(const std::string& s, Pri p){
        if(count==cap) return false;
        buf[tail] = Item{s,p}; tail=(tail+1)%cap; count++; return true;
    }
    std::optional<Item> dequeue(){
        if(count==0) return std::nullopt;
        Item it = buf[head]; head=(head+1)%cap; count--; return it;
    }
};

int main(){
    DualQueue q(4);
    q.enqueueHigh("H1"); q.enqueueLow("L1"); q.enqueueHigh("H2");
    auto a=q.dequeue(); if(a) std::cout<<"pop "<<a->value<<"\n";
    auto b=q.dequeue(); if(b) std::cout<<"pop "<<b->value<<"\n";
    return 0;
}

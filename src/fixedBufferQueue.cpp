// #include "../include/bits/stdc++.h"
#include "interview_utils.h"

using namespace InterviewUtils;


class fixedBufferQueue {
    int* arr;
    int front;
    int rear;
    int currentSize;
    int capacity;
public:
    fixedBufferQueue(const int& capacity){
        this->capacity = capacity;
        this->front = 0;
        this->rear = 0;
        this->currentSize = 0;

        this->arr = new int[capacity];
    }

    ~fixedBufferQueue() {
        delete[] arr;
    }

    void push(int element){
        if(currentSize >= capacity){
            return;
        }

        arr[rear] = element;
        rear = (rear+1)%capacity;
        currentSize++;
    };
    optional<int> pop() {
        if(currentSize <= 0)
            return nullopt;

        int& element = arr[front];
        front = (front+1)%capacity;
        currentSize--;

        return element;
    };
    void printQueue(){

        for(int i=0;i<currentSize;i++){
            cout << arr[(front+i)%capacity] << " ";
        }
    };
};

int main() {
    fixedBufferQueue q(5);
q.push(1);
q.push(2);
q.push(3);
q.pop();
q.push(4);
q.push(5);
q.printQueue();

    return 0;
}

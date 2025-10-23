#include <iostream>
#include <unordered_map>
#include <queue>
#include <vector>
#include <thread>
#include <mutex>
#include <mutex>   // C++17 mutex for read-write access
#include <algorithm>
using namespace std;

class TaskScheduler {
private:
    struct Node {
        queue<int> tasks;
        mutex nodeMutex;  // Each node has its own lock
    };

    unordered_map<int, Node*> nodes;  // Node ID → Node pointer
    mutex mapMutex;            // Protects access to the nodes map (lightweight)

public:
    ~TaskScheduler() {
        for (auto &[id, node] : nodes) delete node;
    }

    // 1️⃣ Add task to node safely
    void addTask(int nodeId, int taskId) {
        Node* node;

        // Acquire shared lock first (multiple threads can read concurrently)
        {
            unique_lock<mutex> readLock(mapMutex);
            auto it = nodes.find(nodeId);
            if (it != nodes.end()) {
                node = it->second;
            } else {
                // Upgrade to unique lock if node doesn't exist
                readLock.unlock();
                unique_lock<mutex> writeLock(mapMutex);
                if (nodes.find(nodeId) == nodes.end()) {
                    nodes[nodeId] = new Node();
                }
                node = nodes[nodeId];
            }
        }

        // Now safely add task under node's own lock
        {
            lock_guard<mutex> lock(node->nodeMutex);
            node->tasks.push(taskId);
            cout << "Task " << taskId << " added to Node " << nodeId << endl;
        }
    }

    // 2️⃣ Print tasks of a node
    void printTaskQueue(int nodeId) {
        unique_lock<mutex> readLock(mapMutex);
        if (nodes.find(nodeId) == nodes.end()) {
            cout << "Node " << nodeId << " not found\n";
            return;
        }
        Node* node = nodes[nodeId];
        lock_guard<mutex> lock(node->nodeMutex);

        queue<int> q = node->tasks; // Copy for safe iteration
        cout << "Node " << nodeId << " → ";
        while (!q.empty()) {
            cout << q.front() << " ";
            q.pop();
        }
        cout << endl;
    }

    // 3️⃣ Run all tasks (in parallel per node)
    void runTask(bool parallel = true) {
        vector<thread> threads;
        vector<Node*> snapshot;
        {
            unique_lock<mutex> readLock(mapMutex);
            for (auto &[_, node] : nodes)
                snapshot.push_back(node);
        }

        if (parallel) {
            // Run one thread per node
            for (auto *node : snapshot) {
                threads.emplace_back([node]() {
                    lock_guard<mutex> lock(node->nodeMutex);
                    while (!node->tasks.empty()) {
                        int task = node->tasks.front();
                        node->tasks.pop();
                        cout << "Node running task " << task << endl;
                        this_thread::sleep_for(chrono::milliseconds(50));
                    }
                });
            }
            for (auto &t : threads) t.join();
        } else {
            // Sequential
            for (auto *node : snapshot) {
                lock_guard<mutex> lock(node->nodeMutex);
                while (!node->tasks.empty()) {
                    cout << "Node running task " << node->tasks.front() << endl;
                    node->tasks.pop();
                }
            }
        }
    }

    // 4️⃣ Rebalance (load balancing)
    void reassembleTasks() {
        vector<int> allTasks;

        // Step 1: Collect all tasks under all nodes
        {
            unique_lock<mutex> readLock(mapMutex);
            for (auto &[id, node] : nodes) {
                lock_guard<mutex> lock(node->nodeMutex);
                while (!node->tasks.empty()) {
                    allTasks.push_back(node->tasks.front());
                    node->tasks.pop();
                }
            }
        }

        // Step 2: Redistribute evenly
        if (allTasks.empty()) return;

        unique_lock<mutex> readLock(mapMutex);
        int numNodes = nodes.size();
        int perNode = allTasks.size() / numNodes;
        int extra = allTasks.size() % numNodes;
        auto it = allTasks.begin();

        for (auto &[id, node] : nodes) {
            lock_guard<mutex> lock(node->nodeMutex);
            int count = perNode + (extra-- > 0 ? 1 : 0);
            for (int i = 0; i < count && it != allTasks.end(); ++i, ++it)
                node->tasks.push(*it);
        }

        cout << "Tasks rebalanced across " << numNodes << " nodes.\n";
    }
};

// Example Usage
int main() {
    TaskScheduler scheduler;

    // Simulate concurrent adds
    thread t1([&](){ for (int i = 1; i <= 5; ++i) scheduler.addTask(1, i); });
    thread t2([&](){ for (int i = 6; i <= 10; ++i) scheduler.addTask(2, i); });
    thread t3([&](){ for (int i = 11; i <= 15; ++i) scheduler.addTask(3, i); });
    t1.join(); t2.join(); t3.join();

    scheduler.printTaskQueue(1);
    scheduler.printTaskQueue(2);
    scheduler.printTaskQueue(3);

    scheduler.reassembleTasks();

    scheduler.runTask(true);
}

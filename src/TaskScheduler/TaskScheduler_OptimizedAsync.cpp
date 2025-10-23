// ============================================================
// File: TaskScheduler_OptimizedAsync.cpp
// Author: Daivik Purani
// Description:
//   Optimized scheduler using std::async and futures.
//   - Launches tasks asynchronously as soon as they become ready.
//   - Uses atomics for indegree counts, minimal locking for ready queue.
//   - Lets C++ runtime handle thread management; reduces contention.
// ============================================================

#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <mutex>
#include <atomic>
#include <future>
#include <chrono>

class TaskSchedulerOptimized {
private:
    std::unordered_map<int, std::vector<int>> graph;
    std::unordered_map<int, std::atomic<int>> indegree;
    std::queue<int> ready;
    std::mutex mtx;
    std::atomic<int> completed{0};
    int numTasks;

    void executeTask(int task) {
        std::cout << "Task " << task << " running on thread "
                  << std::this_thread::get_id() << "\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(100));

        for (int dep : graph[task]) {
            if (--indegree[dep] == 0) {
                std::lock_guard<std::mutex> lock(mtx);
                ready.push(dep);
            }
        }
    }

public:
    TaskSchedulerOptimized(int n, const std::vector<std::pair<int, int>>& deps)
        : numTasks(n) {
        for (auto& e : deps) { // e.first -> e.second
            int u = e.first, v = e.second;
            graph[u].push_back(v);
            indegree[v]++;
        }
        for (int i = 0; i < numTasks; ++i)
            if (indegree[i] == 0) ready.push(i);
    }

    void run() {
        std::vector<std::future<void>> pool;

        while (completed < numTasks) {
            int task = -1;
            {
                std::lock_guard<std::mutex> lock(mtx);
                if (!ready.empty()) {
                    task = ready.front();
                    ready.pop();
                }
            }

            if (task != -1) {
                pool.push_back(std::async(std::launch::async, [&, task] {
                    executeTask(task);
                    completed++;
                }));
            }
        }

        for (auto& f : pool) f.get();
        std::cout << "All tasks completed (optimized async)\n";
    }
};

int main() {
    std::vector<std::pair<int, int>> deps = {
        {0, 1}, {1, 2}, {1, 3}, {3, 4}, {2, 4}
    };
    TaskSchedulerOptimized scheduler(5, deps);
    scheduler.run();
    return 0;
}

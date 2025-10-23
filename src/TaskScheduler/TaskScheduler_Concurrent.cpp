// ============================================================
// File: TaskScheduler_Concurrent.cpp
// Author: Daivik Purani
// Description:
//   Multi-threaded scheduler with condition variables.
//   - Shared ready queue guarded by mutex + condition_variable.
//   - Multiple worker threads execute ready tasks in parallel.
//   - On completion, decrement dependents' indegrees; when it hits 0,
//     push dependent into ready queue. Maximizes parallelism across
//     independent tasks while maintaining correctness.
// ============================================================

#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <chrono>

class TaskSchedulerConcurrent {
private:
    std::unordered_map<int, std::vector<int>> graph;
    std::unordered_map<int, std::atomic<int>> indegree;
    std::queue<int> ready;
    std::mutex mtx;
    std::condition_variable cv;

    int numTasks;
    int numThreads;
    std::atomic<int> completed{0};

    void worker() {
        while (true) {
            int task;
            {
                std::unique_lock<std::mutex> lock(mtx);
                cv.wait(lock, [&] { return !ready.empty() || completed == numTasks; });
                if (completed == numTasks) return;
                task = ready.front(); ready.pop();
            }

            // Simulate work
            std::cout << "Thread " << std::this_thread::get_id()
                      << " executing task " << task << "\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(100));

            // Notify dependents
            for (int dep : graph[task]) {
                if (--indegree[dep] == 0) {
                    std::lock_guard<std::mutex> lock(mtx);
                    ready.push(dep);
                    cv.notify_all();
                }
            }
            completed++;
        }
    }

public:
    TaskSchedulerConcurrent(int n, const std::vector<std::pair<int, int>>& deps, int threads)
        : numTasks(n), numThreads(threads) {
        for (auto& e : deps) { // e.first -> e.second
            int u = e.first, v = e.second;
            graph[u].push_back(v);
            indegree[v]++;
        }
        for (int i = 0; i < numTasks; ++i)
            if (indegree[i] == 0) ready.push(i);
    }

    void run() {
        std::vector<std::thread> pool;
        for (int i = 0; i < numThreads; ++i)
            pool.emplace_back(&TaskSchedulerConcurrent::worker, this);

        {
            std::lock_guard<std::mutex> lock(mtx);
            cv.notify_all();
        }

        for (auto& t : pool) t.join();
        std::cout << "All tasks completed (multi-threaded)\n";
    }
};

int main() {
    std::vector<std::pair<int, int>> deps = {
        {0, 1}, {1, 2}, {1, 3}, {3, 4}, {2, 4}
    };
    TaskSchedulerConcurrent scheduler(5, deps, 3);
    scheduler.run();
    return 0;
}

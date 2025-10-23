#include <atomic>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>
#include <unordered_map>
#include <vector>
#include <chrono>

class TaskSchedulerConcurrent {
   private:
    std::unordered_map<int, std::vector<int>> graph;
    std::unordered_map<int, std::atomic<int>> indegree;
    std::mutex mtx;
    std::condition_variable cv;
    std::queue<int> ready;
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
                task = ready.front();
                ready.pop();
            }

            // Execute task
            std::cout << "Thread " << std::this_thread::get_id() << " executing task " << task
                      << "\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(100));

            // Notify dependent tasks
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
        for (auto& [u, v] : deps) {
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
        std::cout << "All tasks completed\n";
    }
};

int main() {
    // Example: 5 tasks with dependencies
    std::vector<std::pair<int, int>> deps = {{0, 1}, {1, 2}, {0, 3}, {3, 4}};
    TaskSchedulerConcurrent scheduler(5, deps, 2);
    scheduler.run();
    return 0;
}

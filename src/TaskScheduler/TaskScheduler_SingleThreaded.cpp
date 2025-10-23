// ============================================================
// File: TaskScheduler_SingleThreaded.cpp
// Author: Daivik Purani
// Description:
//   Single-threaded task scheduler using topological sorting.
//   - Builds a DAG from (u -> v) dependency pairs.
//   - Computes indegree counts and executes tasks with indegree = 0.
//   - Sequential execution; correctness first, no parallelism.
// ============================================================

#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>

class TaskSchedulerSingle {
private:
    std::unordered_map<int, std::vector<int>> graph;  // adjacency list
    std::unordered_map<int, int> indegree;            // dependency counts
    int numTasks;

public:
    TaskSchedulerSingle(int n, const std::vector<std::pair<int, int>>& deps)
        : numTasks(n) {
        for (auto& e : deps) { // e.first -> e.second
            int u = e.first, v = e.second;
            graph[u].push_back(v);
            indegree[v]++;
        }
    }

    void run() {
        std::queue<int> ready;
        for (int i = 0; i < numTasks; ++i)
            if (indegree[i] == 0) ready.push(i);

        while (!ready.empty()) {
            int task = ready.front(); ready.pop();
            std::cout << "Executing task " << task << "\n";

            for (int dep : graph[task]) {
                if (--indegree[dep] == 0)
                    ready.push(dep);
            }
        }
        std::cout << "All tasks completed (single-threaded)\n";
    }
};

int main() {
    std::vector<std::pair<int, int>> deps = {
        {0, 1}, {1, 2}, {1, 3}, {3, 4}, {2, 4}
    };
    TaskSchedulerSingle scheduler(5, deps);
    scheduler.run();
    return 0;
}

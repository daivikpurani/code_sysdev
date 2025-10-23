// ============================================================
// File: TaskScheduler_Priority.cpp
// Author: Daivik Purani
// Description:
//   Priority-aware scheduler: among ready tasks, run higher-priority
//   ones first (lower numeric value = higher priority by default).
//   - Uses a min-heap (priority_queue with greater comparator).
//   - Single-threaded for clarity; can be extended to concurrent.
// ============================================================

#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <functional>

struct Task {
    int id;
    int priority; // lower value = higher priority
};

struct Cmp {
    bool operator()(const Task& a, const Task& b) const {
        return a.priority > b.priority; // min-heap
    }
};

class TaskSchedulerPriority {
private:
    std::unordered_map<int, std::vector<int>> graph;
    std::unordered_map<int, int> indegree;
    std::unordered_map<int, int> prio;
    int numTasks;

public:
    TaskSchedulerPriority(int n,
                          const std::vector<std::pair<int, int>>& deps,
                          const std::vector<std::pair<int, int>>& priorities)
        : numTasks(n) {
        for (auto& e : deps) {
            int u = e.first, v = e.second;
            graph[u].push_back(v);
            indegree[v]++;
        }
        for (auto& p : priorities) {
            prio[p.first] = p.second;
        }
    }

    void run() {
        std::priority_queue<Task, std::vector<Task>, Cmp> ready;

        for (int i = 0; i < numTasks; ++i) {
            if (indegree[i] == 0) {
                int p = prio.count(i) ? prio[i] : 1000;
                ready.push(Task{i, p});
            }
        }

        while (!ready.empty()) {
            Task t = ready.top(); ready.pop();
            std::cout << "Executing task " << t.id
                      << " (priority " << t.priority << ")\n";

            for (int dep : graph[t.id]) {
                if (--indegree[dep] == 0) {
                    int p = prio.count(dep) ? prio[dep] : 1000;
                    ready.push(Task{dep, p});
                }
            }
        }
        std::cout << "All tasks completed (priority-aware)\n";
    }
};

int main() {
    std::vector<std::pair<int, int>> deps = {
        {0, 2}, {1, 2}, {2, 3}, {2, 4}
    };
    // Lower value => higher priority
    std::vector<std::pair<int, int>> priorities = {
        {0, 5}, {1, 1}, {2, 3}, {3, 2}, {4, 4}
    };

    TaskSchedulerPriority scheduler(5, deps, priorities);
    scheduler.run();
    return 0;
}

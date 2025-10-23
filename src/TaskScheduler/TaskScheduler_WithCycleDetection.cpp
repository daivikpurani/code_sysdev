// ============================================================
// File: TaskScheduler_WithCycleDetection.cpp
// Author: Daivik Purani
// Description:
//   Scheduler with pre-run cycle detection.
//   - Detects cycles via DFS coloring before scheduling.
//   - If a cycle exists, aborts with an error message.
//   - Otherwise, runs single-threaded topo execution for clarity.
// ============================================================

#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>

class TaskSchedulerWithCycleDetection {
private:
    std::unordered_map<int, std::vector<int>> graph;
    std::unordered_map<int, int> indegree;
    int numTasks;

    bool hasCycleUtil(int u, std::vector<int>& color) {
        color[u] = 1; // gray (in stack)
        for (int v : graph[u]) {
            if (color[v] == 1) return true;          // back edge
            if (color[v] == 0 && hasCycleUtil(v, color)) return true;
        }
        color[u] = 2; // black (done)
        return false;
    }

    bool hasCycle() {
        std::vector<int> color(numTasks, 0); // 0=white,1=gray,2=black
        for (int i = 0; i < numTasks; ++i) {
            if (color[i] == 0 && hasCycleUtil(i, color))
                return true;
        }
        return false;
    }

public:
    TaskSchedulerWithCycleDetection(int n, const std::vector<std::pair<int, int>>& deps)
        : numTasks(n) {
        for (auto& e : deps) {
            int u = e.first, v = e.second;
            graph[u].push_back(v);
            indegree[v]++;
        }
    }

    void run() {
        if (hasCycle()) {
            std::cerr << "Error: cycle detected in dependency graph.\n";
            return;
        }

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
        std::cout << "All tasks completed (no cycles)\n";
    }
};

int main() {
    // Example with a cycle: 0->1, 1->2, 2->0
    std::vector<std::pair<int, int>> deps = { {0,1}, {1,2}, {2,0} };
    TaskSchedulerWithCycleDetection scheduler(3, deps);
    scheduler.run();
    return 0;
}

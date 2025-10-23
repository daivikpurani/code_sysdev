#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

// Simple single-threaded scheduler using topological sort
class TaskSchedulerSingle {
   private:
    std::unordered_map<int, std::vector<int>> graph;
    std::unordered_map<int, int> indegree;
    int numTasks;

   public:
    TaskSchedulerSingle(int n, const std::vector<std::pair<int, int>>& deps) : numTasks(n) {
        for (auto& [u, v] : deps) {  // u -> v (u must finish before v)
            graph[u].push_back(v);
            indegree[v]++;
        }
    }

    void run() {
        std::queue<int> ready;
        for (int i = 0; i < numTasks; ++i)
            if (indegree[i] == 0) ready.push(i);

        while (!ready.empty()) {
            int task = ready.front();
            ready.pop();
            std::cout << "Executing task " << task << "\n";

            for (int dep : graph[task])
                if (--indegree[dep] == 0) ready.push(dep);
        }
    }
};

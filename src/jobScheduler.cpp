#include "interview_utils.h";

using namespace std;

// Given external function
extern vector<int> get_next_jobs(const unordered_set<int>& finished);

struct JobScheduler {
    int num_workers;
    mutex m;
    condition_variable not_empty, completed;
    queue<int> ready;
    unordered_set<int> scheduled, finished;
    vector<thread> workers;
    bool stop = false;
    int in_flight = 0;
    bool job_done = false;

    JobScheduler(int n = thread::hardware_concurrency())
        : num_workers(n) {}

    void start() {
        for (int i = 0; i < num_workers; i++)
            workers.emplace_back([this]{ workerLoop(); });
    }

    void submit_initial(const vector<int>& initial_jobs) {
        lock_guard<mutex> lk(m);
        for (int id : initial_jobs)
            if (scheduled.insert(id).second)
                ready.push(id);
        not_empty.notify_all();
    }

    void run_all() {
        for (;;) {
            unordered_set<int> snapshot;
            vector<int> next;
            {   // wait for a job completion or all done
                unique_lock<mutex> lk(m);
                completed.wait(lk, [this]{
                    return job_done || (ready.empty() && in_flight == 0);
                });
                if (ready.empty() && in_flight == 0) break;
                job_done = false;
                snapshot = finished;
            }
            // call oracle outside the lock
            next = get_next_jobs(snapshot);
            // enqueue any new jobs
            {
                lock_guard<mutex> lk(m);
                for (int id : next)
                    if (scheduled.insert(id).second)
                        ready.push(id);
                if (!next.empty()) not_empty.notify_all();
            }
        }

        // shutdown workers
        {
            lock_guard<mutex> lk(m);
            stop = true;
            not_empty.notify_all();
        }
        for (auto& t : workers) t.join();
    }

private:
    void workerLoop() {
        for (;;) {
            int id;
            {
                unique_lock<mutex> lk(m);
                while (ready.empty() && !stop)
                    not_empty.wait(lk);
                if (stop && ready.empty()) return;
                id = ready.front(); ready.pop();
                in_flight++;
            }
            // Simulate job execution (replace with real job)
            cout << "Running job " << id << endl;
            this_thread::sleep_for(100ms);
            {
                lock_guard<mutex> lk(m);
                finished.insert(id);
                in_flight--;
                job_done = true;
            }
            completed.notify_one();
        }
    }
};

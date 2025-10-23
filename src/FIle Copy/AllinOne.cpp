#include <iostream>
#include <fstream>
#include <vector>
#include <thread>
#include <future>
#include <mutex>
#include <queue>
#include <condition_variable>
#include <functional>
#include <sys/stat.h>
#include <string>
#include <algorithm>

// ============================================================
// 1️⃣ Single-threaded version (baseline correctness)
// ============================================================

void copyFileSingleThread(const std::string& src, const std::string& dest) {
    std::ifstream in(src, std::ios::binary);
    std::ofstream out(dest, std::ios::binary);

    if (!in || !out) {
        std::cerr << "Error opening files\n";
        return;
    }

    std::vector<char> buffer(8192);
    while (in.read(buffer.data(), buffer.size()) || in.gcount() > 0)
        out.write(buffer.data(), in.gcount());

    std::cout << "Copy complete (single-threaded)\n";
}

// ============================================================
// 2️⃣ Naive multi-threaded version (shared lock on writes)
// ============================================================

std::mutex ioMutex; // shared lock for synchronized writes

void copyChunkNaive(const std::string& src, const std::string& dest, size_t start, size_t end) {
    std::ifstream in(src, std::ios::binary);
    std::ofstream out(dest, std::ios::binary | std::ios::in | std::ios::out);
    if (!in || !out) return;

    in.seekg(start);
    out.seekp(start);

    std::vector<char> buffer(8192);
    size_t remaining = end - start;

    while (remaining > 0) {
        size_t toRead = std::min(remaining, buffer.size());
        in.read(buffer.data(), toRead);
        std::streamsize bytesRead = in.gcount();
        {
            std::lock_guard<std::mutex> lock(ioMutex);
            out.write(buffer.data(), bytesRead);
        }
        remaining -= bytesRead;
    }
}

void copyFileNaive(const std::string& src, const std::string& dest, int numThreads) {
    struct stat st;
    if (stat(src.c_str(), &st) != 0) return;
    size_t fileSize = st.st_size;

    // Create destination file with correct size
    std::ofstream out(dest, std::ios::binary);
    out.seekp(fileSize - 1);
    out.write("", 1);
    out.close();

    size_t chunk = fileSize / numThreads;
    std::vector<std::thread> threads;

    for (int i = 0; i < numThreads; ++i) {
        size_t start = i * chunk;
        size_t end = (i == numThreads - 1) ? fileSize : start + chunk;
        threads.emplace_back(copyChunkNaive, src, dest, start, end);
    }

    for (auto& t : threads) t.join();
    std::cout << "Copy complete (multi-threaded, naive)\n";
}

// ============================================================
// 3️⃣ Optimized chunked version (no shared mutex, disjoint I/O)
// ============================================================

void copyChunkOptimized(const std::string& src, const std::string& dest, size_t start, size_t end) {
    std::ifstream in(src, std::ios::binary);
    std::ofstream out(dest, std::ios::binary | std::ios::in | std::ios::out);
    if (!in || !out) return;

    in.seekg(start);
    out.seekp(start);

    std::vector<char> buffer(8192);
    size_t remaining = end - start;
    while (remaining > 0) {
        size_t toRead = std::min(remaining, buffer.size());
        in.read(buffer.data(), toRead);
        std::streamsize bytesRead = in.gcount();
        out.write(buffer.data(), bytesRead);
        remaining -= bytesRead;
    }
}

void copyFileOptimized(const std::string& src, const std::string& dest, int numThreads) {
    struct stat st;
    if (stat(src.c_str(), &st) != 0) return;
    size_t fileSize = st.st_size;

    // Create destination file
    std::ofstream out(dest, std::ios::binary);
    out.seekp(fileSize - 1);
    out.write("", 1);
    out.close();

    size_t chunk = fileSize / numThreads;
    std::vector<std::thread> threads;

    for (int i = 0; i < numThreads; ++i) {
        size_t start = i * chunk;
        size_t end = (i == numThreads - 1) ? fileSize : start + chunk;
        threads.emplace_back(copyChunkOptimized, src, dest, start, end);
    }

    for (auto& t : threads) t.join();
    std::cout << "Copy complete (optimized multi-threaded)\n";
}

// ============================================================
// 4️⃣ Asynchronous I/O version (std::async tasks)
// ============================================================

void copyChunkAsync(const std::string& src, const std::string& dest, size_t start, size_t end) {
    std::ifstream in(src, std::ios::binary);
    std::ofstream out(dest, std::ios::binary | std::ios::in | std::ios::out);
    if (!in || !out) return;

    in.seekg(start);
    out.seekp(start);

    std::vector<char> buffer(8192);
    size_t remaining = end - start;

    while (remaining > 0) {
        size_t toRead = std::min(remaining, buffer.size());
        in.read(buffer.data(), toRead);
        std::streamsize bytesRead = in.gcount();
        out.write(buffer.data(), bytesRead);
        remaining -= bytesRead;
    }
}

void copyFileAsync(const std::string& src, const std::string& dest, int numTasks) {
    struct stat st;
    if (stat(src.c_str(), &st) != 0) return;
    size_t fileSize = st.st_size;

    // Pre-create destination file
    std::ofstream out(dest, std::ios::binary);
    out.seekp(fileSize - 1);
    out.write("", 1);
    out.close();

    size_t chunk = fileSize / numTasks;
    std::vector<std::future<void>> tasks;

    for (int i = 0; i < numTasks; ++i) {
        size_t start = i * chunk;
        size_t end = (i == numTasks - 1) ? fileSize : start + chunk;
        tasks.push_back(std::async(std::launch::async, copyChunkAsync, src, dest, start, end));
    }

    for (auto& f : tasks) f.get();
    std::cout << "Copy complete (asynchronous I/O)\n";
}

// ============================================================
// 5️⃣ Thread pool version (controlled concurrency)
// ============================================================

class ThreadPool {
private:
    std::vector<std::thread> workers;
    std::queue<std::function<void()>> tasks;
    std::mutex mtx;
    std::condition_variable cv;
    bool stop = false;

    void workerLoop() {
        while (true) {
            std::function<void()> task;
            {
                std::unique_lock<std::mutex> lock(mtx);
                cv.wait(lock, [this] { return stop || !tasks.empty(); });
                if (stop && tasks.empty()) return;
                task = std::move(tasks.front());
                tasks.pop();
            }
            task();
        }
    }

public:
    explicit ThreadPool(int n) {
        for (int i = 0; i < n; ++i)
            workers.emplace_back([this] { workerLoop(); });
    }

    void enqueue(std::function<void()> task) {
        {
            std::lock_guard<std::mutex> lock(mtx);
            tasks.push(std::move(task));
        }
        cv.notify_one();
    }

    ~ThreadPool() {
        {
            std::lock_guard<std::mutex> lock(mtx);
            stop = true;
        }
        cv.notify_all();
        for (auto& w : workers) w.join();
    }
};

void copyChunkTask(const std::string& src, const std::string& dest, size_t start, size_t end) {
    std::ifstream in(src, std::ios::binary);
    std::ofstream out(dest, std::ios::binary | std::ios::in | std::ios::out);
    if (!in || !out) return;

    in.seekg(start);
    out.seekp(start);

    std::vector<char> buffer(8192);
    size_t remaining = end - start;
    while (remaining > 0) {
        size_t toRead = std::min(remaining, buffer.size());
        in.read(buffer.data(), toRead);
        std::streamsize bytesRead = in.gcount();
        out.write(buffer.data(), bytesRead);
        remaining -= bytesRead;
    }
}

void copyFileThreadPool(const std::string& src, const std::string& dest, int poolSize, int numChunks) {
    struct stat st;
    if (stat(src.c_str(), &st) != 0) return;
    size_t fileSize = st.st_size;

    // Create destination file
    std::ofstream out(dest, std::ios::binary);
    out.seekp(fileSize - 1);
    out.write("", 1);
    out.close();

    ThreadPool pool(poolSize);
    size_t chunk = fileSize / numChunks;

    for (int i = 0; i < numChunks; ++i) {
        size_t start = i * chunk;
        size_t end = (i == numChunks - 1) ? fileSize : start + chunk;
        pool.enqueue([src, dest, start, end] {
            copyChunkTask(src, dest, start, end);
        });
    }

    std::cout << "Copy complete (thread pool)\n";
}

// ============================================================
// Example main() for testing
// ============================================================

int main() {
    std::string src = "source.bin";
    std::string dest = "dest.bin";

    // Uncomment the version you want to run
    // copyFileSingleThread(src, dest);
    // copyFileNaive(src, dest, 4);
    // copyFileOptimized(src, dest, 4);
    // copyFileAsync(src, dest, 4);
    // copyFileThreadPool(src, dest, 4, 8);

    return 0;
}

// ============================================================
// 🎯 Interview summary quote (memorize this)
// ============================================================

/*
"I’d start with a single-threaded version first to guarantee correctness —
just a basic sequential read/write loop with no data corruption.
Once that’s working, I’d parallelize it by dividing the file into disjoint byte ranges,
spawning multiple threads where each copies a specific chunk from the source to destination.
Because each thread writes to a non-overlapping region, there’s no race condition,
and we don’t need locks — file offsets provide natural isolation.
If thread creation overhead is high, I’d move to a thread pool to control concurrency,
and if the disk supports it, I’d overlap read/write latency with async I/O.
That way, correctness is ensured, and throughput is maximized within hardware limits."
*/

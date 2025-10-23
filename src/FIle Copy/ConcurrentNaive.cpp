#include <sys/stat.h>

#include <fstream>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

/*
Concept:

Each thread copies a chunk of bytes.

Uses one shared mutex to serialize writes (safe but not optimal).

Threads still speed up read latency, but writes are serialized.

✅ Correct
❌ Inefficient — too much locking on writes

*/
// Shared mutex for synchronized output writes
std::mutex ioMutex;

void copyChunk(const std::string& src, const std::string& dest, size_t start, size_t end) {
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

// Simple concurrent version using threads and global mutex
void copyFileConcurrent(const std::string& src, const std::string& dest, int numThreads) {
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
        threads.emplace_back(copyChunk, src, dest, start, end);
    }

    for (auto& t : threads) t.join();

    std::cout << "Copy complete (multi-threaded, naive)\n";
}

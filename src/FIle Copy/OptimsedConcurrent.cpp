#include <sys/stat.h>        // For stat() to get file size
#include <fstream>           // For ifstream / ofstream
#include <iostream>          // For cout / cerr
#include <string>            // For string
#include <thread>            // For thread
#include <vector>            // For vector of threads
#include <algorithm>         // For min

using namespace std;

/*
------------------------------------------------------------------
Optimized Multi-Threaded File Copy

Goal:
  Copy a large file in parallel using multiple threads.
  Each thread handles a distinct portion (chunk) of the file.

Key Idea:
  - Divide the file into disjoint byte ranges.
  - Each thread reads and writes its assigned range independently.
  - No overlap between threads → no locking required.
  - Greatly improves throughput on SSDs and multicore systems.

Advantages:
  ✅ No mutex contention
  ✅ High throughput on parallel storage
  ✅ Simple linear scaling with number of threads

------------------------------------------------------------------
*/

// Function executed by each thread — copies one chunk of the file.
void copyChunkOptimized(const string& src, const string& dest, size_t start, size_t end) {
    // Open source file for binary reading.
    ifstream in(src, ios::binary);
    // Open destination file for binary read/write (random access allowed).
    ofstream out(dest, ios::binary | ios::in | ios::out);

    // Validate successful file opening.
    if (!in || !out) {
        cerr << "Error: Failed to open files in thread.\n";
        return;
    }

    // Move read and write pointers to this thread's starting offset.
    in.seekg(start);
    out.seekp(start);

    // Create a temporary buffer to transfer data in chunks.
    vector<char> buffer(8192);  // 8 KB buffer per thread

    // Track how many bytes remain to be copied by this thread.
    size_t remaining = end - start;

    // Continue copying until all bytes for this chunk are written.
    while (remaining > 0) {
        // Decide how many bytes to read this iteration.
        size_t toRead = min(remaining, buffer.size());

        // Read from source file into buffer.
        in.read(buffer.data(), toRead);

        // Get number of bytes actually read (could be smaller than requested).
        streamsize bytesRead = in.gcount();

        // Write the read bytes into the destination file.
        out.write(buffer.data(), bytesRead);

        // Subtract copied bytes from remaining total.
        remaining -= bytesRead;
    }
}

// Main function that coordinates multi-threaded file copy.
void copyFileOptimized(const string& src, const string& dest, int numThreads) {
    struct stat st;

    // Retrieve file size using stat().
    if (stat(src.c_str(), &st) != 0) {
        cerr << "Error: Could not stat source file.\n";
        return;
    }

    size_t fileSize = st.st_size;  // Total size of the source file.

    // Step 1: Pre-size destination file so all threads can safely write to it.
    {
        ofstream out(dest, ios::binary);
        // Move file pointer to the last byte position.
        out.seekp(fileSize - 1);
        // Write one dummy byte to ensure the file is allocated to full size.
        out.write("", 1);
    } // Automatically closes the output file when scope ends.

    // Step 2: Calculate how many bytes each thread should process.
    size_t chunk = fileSize / numThreads;

    // Vector to store all thread objects.
    vector<thread> threads;

    // Step 3: Create threads, each handling one range of the file.
    for (int i = 0; i < numThreads; ++i) {
        size_t start = i * chunk;
        // The last thread handles any leftover bytes.
        size_t end = (i == numThreads - 1) ? fileSize : start + chunk;

        // Launch a thread to copy its designated range.
        threads.emplace_back(copyChunkOptimized, src, dest, start, end);
    }

    // Step 4: Wait for all threads to finish copying.
    for (auto& t : threads) {
        t.join();
    }

    // Step 5: Print a success message once all threads are done.
    cout << "Copy complete (optimized multi-threaded)\n";
}

// Entry point — demonstrates usage of the optimized copy function.
int main() {
    // Define source and destination file names.
    string srcFile = "source.dat";
    string destFile = "dest.dat";

    // Number of threads to use for copying.
    int numThreads = 4;

    // Announce start of copy operation.
    cout << "Starting optimized copy using " << numThreads << " threads...\n";

    // Perform the copy operation.
    copyFileOptimized(srcFile, destFile, numThreads);

    return 0;
}

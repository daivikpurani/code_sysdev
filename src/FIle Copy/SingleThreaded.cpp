#include <fstream>
#include <iostream>
#include <string>
#include <vector>
/*
Key idea:

Straightforward copy using read/write.

Correct and easy to verify.

Bottleneck: only one thread does I/O.

*/
// Single-threaded version: simple and correct, no concurrency

using namespace std;
void copyFileSingleThread(const  string& src, const  string& dest) {
     ifstream in(src,  ios::binary);
     ofstream out(dest,  ios::binary);

    if (!in || !out) {
         cerr << "Error opening files\n";
        return;
    }

    // Copy data in chunks for efficiency
     vector<char> buffer(8192);
    while (in.read(buffer.data(), buffer.size()) || in.gcount() > 0)
        out.write(buffer.data(), in.gcount());

     cout << "Copy complete (single-threaded)\n";
}

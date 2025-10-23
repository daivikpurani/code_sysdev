#ifndef INTERVIEW_UTILS_H
#define INTERVIEW_UTILS_H

// ============================================================================
// C++ INTERVIEW PRACTICE - COMPREHENSIVE HEADER
// Similar to bits/stdc++.h but focused on interview problems
// ============================================================================

// Threading & Concurrency (Essential for system design problems)
#include <atomic>
#include <condition_variable>
#include <future>
#include <mutex>
#include <shared_mutex>
#include <thread>
// #include <semaphore>  // C++20 - commented out for C++17 compatibility

// Data Structures (Core for most problems)
#include <array>
#include <bitset>
#include <deque>
#include <list>
#include <map>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>  // for pair
#include <vector>

// Algorithms & Utilities
#include <algorithm>
#include <functional>
#include <iterator>
#include <numeric>
#include <optional>
// #include <variant>  // C++17 - commented out for broader compatibility
// #include <any>      // C++17 - commented out for broader compatibility

// Memory Management
#include <memory>
#include <new>

// I/O & Utilities
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

// Time & Random
#include <chrono>
#include <ctime>
#include <random>

// Type Traits & Meta-programming
#include <limits>
#include <type_traits>

// Math & Numeric
#include <cmath>
#include <complex>

// C Standard Library (commonly used)
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>

// ============================================================================
// COMMON UTILITY FUNCTIONS FOR INTERVIEWS
// ============================================================================

namespace InterviewUtils {

using namespace std;
// Print utilities - Fixed template specialization
template <typename T>
void print(const T& container, const string& label = "") {
    if (!label.empty()) cout << label << ": ";

    // Handle vector<int> and vector<string> specially
    if (typeid(T) == typeid(vector<int>) || typeid(T) == typeid(vector<string>)) {
        cout << "[";
        for (size_t i = 0; i < container.size(); i++) {
            cout << container[i];
            if (i < container.size() - 1) cout << ", ";
        }
        cout << "]" << endl;
    } else {
        for (const auto& item : container) {
            cout << item << " ";
        }
        cout << endl;
    }
}

template <typename T>
void printMatrix(const vector<vector<T>>& matrix) {
    for (const auto& row : matrix) {
        print(row);
    }
}

// Generate test data
vector<int> generateRandomArray(int size, int min = 1, int max = 100) {
    vector<int> arr(size);
    srand(time(nullptr));
    for (int i = 0; i < size; i++) {
        arr[i] = min + rand() % (max - min + 1);
    }
    return arr;
}

// Time measurement
template <typename Func>
void measureTime(const string& name, Func func) {
    auto start = chrono::high_resolution_clock::now();
    func();
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
    cout << name << " took " << duration.count() << " microseconds" << endl;
}

// Common data structure helpers
template <typename T>
void swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// Binary search helpers
template <typename T>
int binarySearch(const vector<T>& arr, T target) {
    int left = 0, right = arr.size() - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) return mid;
        if (arr[mid] < target)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1;
}

// Graph utilities
vector<vector<int>> createAdjacencyList(int n, const vector<pair<int, int>>& edges) {
    vector<vector<int>> graph(n);
    for (const auto& edge : edges) {
        graph[edge.first].push_back(edge.second);
        graph[edge.second].push_back(edge.first);  // undirected
    }
    return graph;
}

// String utilities
vector<string> split(const string& str, char delimiter) {
    vector<string> tokens;
    stringstream ss(str);
    string token;
    while (getline(ss, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

string join(const vector<string>& tokens, const string& delimiter) {
    if (tokens.empty()) return "";
    string result = tokens[0];
    for (size_t i = 1; i < tokens.size(); i++) {
        result += delimiter + tokens[i];
    }
    return result;
}
}  // namespace InterviewUtils

// ============================================================================
// COMMON MACROS FOR INTERVIEWS
// ============================================================================

#define ll long long
#define vi vector<int>
#define vvi vector<vector<int>>
#define pii pair<int, int>
#define vpii vector<pair<int, int>>
#define pb push_back
#define mp make_pair
#define fi first
#define se second
#define sz(x) ((int)(x).size())
#define all(x) (x).begin(), (x).end()
#define rep(i, a, b) for (int i = a; i < b; i++)
#define REP(i, a, b) for (int i = a; i <= b; i++)

// Debug macros
#define debug(x) cerr << #x << " = " << x << endl
#define debug2(x, y) cerr << #x << " = " << x << ", " << #y << " = " << y << endl

// Common constants
const int INF = 1e9;
const ll LLINF = 1e18;
const int MOD = 1e9 + 7;

#endif  // INTERVIEW_UTILS_H

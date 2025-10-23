#include <unistd.h>

#include <ctime>
#include <iostream>

#include "../include/requestTracker.h"

using namespace std;

void runRequestTrackerTests() {
    cout << "=== Request Tracker Tests ===" << endl;

    requestTracker tracker;

    // Test case 1: Basic request counting
    string testIP = "192.168.1.1";

    // Record some requests
    tracker.RecordRequest(testIP);
    tracker.RecordRequest(testIP);
    tracker.RecordRequest(testIP);

    int count = tracker.getCount(testIP);
    cout << "\nTest case 1: Recorded 3 requests for IP " << testIP;
    cout << "\nCount returned: " << count;
    cout << "\nTest " << (count == 3 ? "PASSED" : "FAILED");

    // Test case 2: Multiple IPs
    string testIP2 = "10.0.0.1";
    tracker.RecordRequest(testIP2);
    tracker.RecordRequest(testIP2);
    count = tracker.getCount(testIP2);
    cout << "\n\nTest case 2: Multiple IPs";
    cout << "\nCount for " << testIP2 << ": " << count;
    cout << "\nCount for " << testIP << ": " << tracker.getCount(testIP);
    cout << "\nTest " << (count == 2 && tracker.getCount(testIP) == 3 ? "PASSED" : "FAILED");

    // Test case 3: Window expiration
    cout << "\n\nTest case 3: Window expiration";
    cout << "\nWaiting for 5 seconds...";
    sleep(5);  // Simulate time passing
    count = tracker.getCount(testIP);
    cout << "\nCount after delay: " << count;
    cout << "\nTest " << (count < 3 ? "PASSED" : "FAILED");

    // Test case 4: Edge case - Empty IP
    cout << "\n\nTest case 4: Empty IP string";
    string emptyIP = "";
    tracker.RecordRequest(emptyIP);
    count = tracker.getCount(emptyIP);
    cout << "\nCount for empty IP: " << count;
    cout << "\nTest " << (count == 1 ? "PASSED" : "FAILED");

    // Test case 5: Edge case - Invalid IP format
    cout << "\n\nTest case 5: Invalid IP format";
    string invalidIP = "256.256.256.256";  // Invalid IP
    tracker.RecordRequest(invalidIP);
    count = tracker.getCount(invalidIP);
    cout << "\nCount for invalid IP: " << count;
    cout << "\nNote: System accepts invalid IPs - potential security issue";

    // Test case 6: Rapid requests
    cout << "\n\nTest case 6: Rapid requests";
    string rapidIP = "172.16.0.1";
    for (int i = 0; i < 1000; i++) {
        tracker.RecordRequest(rapidIP);
    }
    count = tracker.getCount(rapidIP);
    cout << "\nCount after 1000 rapid requests: " << count;
    cout << "\nPotential memory concern with large number of requests";

    cout << "\nAll tests completed!" << endl;
}

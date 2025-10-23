
# Q6: Dual Queue Sharing One Bounded Buffer
Two logical queues (High/Low) share one circular buffer.
Variations show: single-threaded baseline, mutex+CV thread-safe, semaphore-based,
and weighted fairness.

Types: all variations use `std::string` payloads.
To change types, replace `std::string` with your desired type and adjust containers accordingly.

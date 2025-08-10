#include <iostream>
#include <thread>
#include <chrono>
#include <mutex>
#include <condition_variable>

std::mutex mtx;
std::condition_variable cv;

void worker() {
    std::unique_lock<std::mutex> lock(mtx);
    std::cout << "Worker started\n";
    cv.wait_for(lock, std::chrono::seconds(1));
    std::cout << "Worker finished\n";
}

int main() {
    std::thread t(worker);
    t.join();
    return 0;
}

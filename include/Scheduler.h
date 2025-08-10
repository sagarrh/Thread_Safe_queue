#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <thread>
#include <atomic>
#include <memory>
#include <chrono>
#include "ThreadSafeQueue.h"
#include "Job.h"

class Scheduler {
private:
    std::shared_ptr<ThreadSafeQueue<std::shared_ptr<Job>>> jobQueue_;
    std::thread schedulerThread_;
    std::atomic<bool> running_;
    int jobIdCounter_;
    std::chrono::milliseconds interval_;

    void run();

public:
    explicit Scheduler(std::shared_ptr<ThreadSafeQueue<std::shared_ptr<Job>>> queue,
                       std::chrono::milliseconds interval = std::chrono::milliseconds(500));
    ~Scheduler();

    void start();
    void stop();
    void join();
};

#endif // SCHEDULER_H

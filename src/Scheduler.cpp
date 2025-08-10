#include "Scheduler.h"
#include <iostream>
#include <memory>
#include <thread>

Scheduler::Scheduler(std::shared_ptr<ThreadSafeQueue<std::shared_ptr<Job>>> queue,
                     std::chrono::milliseconds interval)
    : jobQueue_(queue), running_(false), jobIdCounter_(0), interval_(interval) {}

Scheduler::~Scheduler() {
    if (schedulerThread_.joinable()) {
        stop();
        join();
    }
}

void Scheduler::start() {
    running_ = true;
    schedulerThread_ = std::thread(&Scheduler::run, this);
}

void Scheduler::stop() {
    running_ = false;
}

void Scheduler::join() {
    if (schedulerThread_.joinable()) {
        schedulerThread_.join();
    }
}

void Scheduler::run() {
    while (running_) {
        auto job = std::make_shared<Job>(++jobIdCounter_);
        std::cout << "[Scheduler] Adding job ID: " << job->getId() << std::endl;
        jobQueue_->enqueue(job);
        std::this_thread::sleep_for(interval_);
    }
    std::cout << "[Scheduler] Stopped." << std::endl;
}

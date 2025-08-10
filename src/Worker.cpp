#include "Worker.h"
#include <iostream>
#include <thread>

Worker::Worker(std::shared_ptr<ThreadSafeQueue<std::shared_ptr<Job>>> queue)
    : jobQueue_(queue), running_(false) {}

Worker::~Worker() {
    if (workerThread_.joinable()) {
        stop();
        join();
    }
}
void Worker::start() {
    running_ = true;
    workerThread_ = std::thread(&Worker::run, this);
}
void Worker::stop() {
    running_ = false;
    //requires a shutdown strategy we'll implement later.
}
void Worker::join() {
    if (workerThread_.joinable()) {
        workerThread_.join();
    }
}
void Worker::run() {
    while (running_) {
        std::shared_ptr<Job> job = jobQueue_->dequeue();
        if (job) {
            std::cout << "[Worker] Processing job ID: " << job->getId() << std::endl;
            job->execute();
        } else {   
            break;
        }
    }
    std::cout << "[Worker] Stopped." << std::endl;
}

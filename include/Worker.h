#ifndef WORKER_H
#define WORKER_H

#include <thread>
#include <atomic>
#include <memory>
#include "ThreadSafeQueue.h"
#include "Job.h"

class Worker {
private:
    std::thread workerThread_;
    std::shared_ptr<ThreadSafeQueue<std::shared_ptr<Job>>> jobQueue_;
    std::atomic<bool> running_;

    void run(); 

public:
    explicit Worker(std::shared_ptr<ThreadSafeQueue<std::shared_ptr<Job>>> queue);
    ~Worker();

    
    void start();

   
    void stop();

    
    void join();
};

#endif // WORKER_H

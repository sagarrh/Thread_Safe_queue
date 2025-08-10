#include <iostream>
#include <vector>
#include <memory>
#include <chrono>
#include <thread>
   

#include "Job.h"
#include "ThreadSafeQueue.h"
#include "Worker.h"
#include "Scheduler.h"

int main() {
    
    auto jobQueue = std::make_shared<ThreadSafeQueue<std::shared_ptr<Job>>>();
    const int numWorkers = 4;
    std::vector<std::unique_ptr<Worker>> workers;
    for (int i = 0; i < numWorkers; ++i) {
        workers.emplace_back(std::make_unique<Worker>(jobQueue));
    }
    Scheduler scheduler(jobQueue, std::chrono::milliseconds(300));

for (auto& worker : workers) {
     worker->start();}
    scheduler.start();

   
    std::this_thread::sleep_for(std::chrono::seconds(5));
    scheduler.stop();
    scheduler.join();

  
    for (int i = 0; i < numWorkers; ++i) {
        jobQueue->enqueue(nullptr);
    }
    for (auto& worker : workers) {
        worker->stop();
    }

 
    for (auto& worker : workers) {
        worker->join();
    }

    std::cout << "Simulation finished." << std::endl;
    return 0;
}

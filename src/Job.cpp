#include "Job.h"
#include <thread>
#include <chrono>   

Job::Job(int jobId) : id(jobId) {}

int Job::getId() const {
    return id;
}

void Job::execute() const {
 
    std::cout << "[Job " << id << "] Starting execution.\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    std::cout << "[Job " << id << "] Finished execution.\n";
}

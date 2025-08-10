#ifndef JOB_H
#define JOB_H

#include <iostream>
#include <chrono>
#include <thread>

class Job {
private:
    int id;
public:
    explicit Job(int jobId);
    virtual ~Job() = default;
    int getId() const;
    virtual void execute() const;
};

#endif // JOB_H

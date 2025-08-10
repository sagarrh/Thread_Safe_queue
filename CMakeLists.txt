cmake_minimum_required(VERSION 3.10)
project(JobQueueSimulator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)


include_directories(include)


set(SOURCES
    src/Job.cpp
    src/ThreadSafeQueue.cpp
    src/Worker.cpp
    src/Scheduler.cpp
    src/main.cpp
)

add_executable(job_queue_simulator ${SOURCES})


set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)
target_link_libraries(job_queue_simulator Threads::Threads)

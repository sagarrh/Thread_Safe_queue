#include "ThreadSafeQueue.h"
#include <mutex>
#include <condition_variable>

template <typename T>
void ThreadSafeQueue<T>::enqueue(T item) {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        queue_.push(std::move(item));
    }
    cond_var_.notify_one();
}

template <typename T>
T ThreadSafeQueue<T>::dequeue() {
    std::unique_lock<std::mutex> lock(mutex_);
    cond_var_.wait(lock, [this]() { return !queue_.empty(); });
    T item = std::move(queue_.front());
    queue_.pop();
    return item;
}

template <typename T>
bool ThreadSafeQueue<T>::try_dequeue(T& result) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (queue_.empty())
        return false;
    result = std::move(queue_.front());
    queue_.pop();
    return true;
}

template <typename T>
bool ThreadSafeQueue<T>::empty() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return queue_.empty();
}

// Explicit instantiation for shared_ptr<Job>
// template class ThreadSafeQueue<std::shared_ptr<Job>>;

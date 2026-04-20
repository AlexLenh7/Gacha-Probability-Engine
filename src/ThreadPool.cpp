#include "ThreadPool.hpp"

// Implements the constructor and destructor.

ThreadPool::ThreadPool(std::size_t numThreads) {

    // Reserve space in workers_ for numThreads threads.
    workers_.reserve(numThreads);

    // creates the workers based on # of passed threads
    for (int i = 0; i < numThreads; i++) {
        workers_.emplace_back([this](){
            // loop through creating the task
            while(true) {
                std::function<void()> task;
                {
                    std::unique_lock<std::mutex> lock(mutex_);
                    
                    // wait until there is work or stop
                    cv_.wait(lock, [this] { return stop_ || !tasks_.empty(); });
                    
                    if (stop_ && tasks_.empty()) return;
                    
                    task = std::move(tasks_.front());
                    
                    tasks_.pop();
                }
                task();
            }
        });
    }
}


ThreadPool::~ThreadPool() {

    // Lock mutex_ with a std::lock_guard, set stop_ = true
    // The lock_guard releases the mutex when the block ends
    {
        std::lock_guard<std::mutex> lock(mutex_);
        stop_ = true;
    } // <- destroys lock_guard here, mutex released automatically 
    
    // notifies workers after releasing the lock
    cv_.notify_all();

    // Loop over workers_ and call w.join() on each thread
    // join() blocks until that thread's function returns
    // After join() returns, the thread has fully exited
    for (std::thread& worker : workers_) {
        worker.join();
    }
}

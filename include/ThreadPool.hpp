#pragma once
#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <future>

class ThreadPool {
public:

    // Constructor spins up numThreads worker threads.
    explicit ThreadPool(std::size_t numThreads);

    // enqueue() submit a callable task, get back a future for its result.
    template <typename F>
    auto enqueue(F&& f) -> std::future<decltype(f())> {

        // shared_ptr to a packaged_task wrapping f
        auto task = std::make_shared<std::packaged_task<decltype(f())()>>(std::forward<F>(f));

        // Get the future from the packaged_task before moving it
        std::future<decltype(f())> result = task->get_future();

        // Lock mutex_, push a lambda onto tasks_ that invokes (*task)()
        {
        std::unique_lock<std::mutex> lock(mutex_);
        tasks_.emplace([task]() { (*task)(); });
        }

        // Call cv_.notify_one() to wake a sleeping worker
        cv_.notify_one();

        // Return the future
        return result;
    }

    // Destructor signals all workers to stop and joins them
    ~ThreadPool();

    // disable copy and move.
    // A ThreadPool with live threads should never be copied or moved —
    // copying thread handles is undefined, and moving would leave the
    // original in an indeterminate state with joined threads
    ThreadPool(const ThreadPool&)            = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;
    ThreadPool(ThreadPool&&)                 = delete;
    ThreadPool& operator=(ThreadPool&&)      = delete;

private:
    std::vector<std::thread> workers_;

    std::queue<std::function<void()>> tasks_;
    
    std::mutex mutex_;

    std::condition_variable cv_; 

    bool stop_ = false;
};

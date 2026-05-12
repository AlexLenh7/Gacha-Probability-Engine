#include "Simulator.hpp"
#include "ThreadPool.hpp"
#include "ResultSet.hpp"
#include "Renderer.hpp"
#include "Serializer.hpp"

#include <iostream>
#include <vector>
#include <future>
#include <thread>
#include <filesystem>
#include <iterator>
#include <chrono>

ResultSet runSimulation(const Banner& banner, int totalSims, int batchSize, ThreadPool& pool) {
    int numBatches = totalSims / batchSize;

    // reserve numBatches capacity to avoid reallocations
    std::vector<std::future<ResultSet>> futures;
    futures.reserve(numBatches);

    // loop through numBatches queue each thread to its own simulator
    for (int i = 0; i < numBatches; i++) {
        futures.push_back(pool.enqueue([banner, batchSize]() {
            Simulator<RNG> sim(banner);
            return sim.runBatch(batchSize);
        }));
    }

    ResultSet combined;
    // loop through futures and merge the results
    // get() blocks futures until its ready bounding overall time to slowest batch
    for(auto& f : futures) {
        combined.merge(f.get());
    }
    return combined;
}

void print_save_games(const Banner& banner, ResultSet& sim_result) {
    std::filesystem::path savePath = std::filesystem::path("../saves") / (banner.gameName + ".sim");
    
    try {
        Serializer::save(sim_result, banner, savePath.string());
    }
    catch(const std::exception& e) {
        std::cerr << e.what() << '\n';
    }

    Renderer::printStats(sim_result, banner);
    Renderer::printHistogram(sim_result);
    Serializer::report("../saves");
}

int main() {

    // define the banner config
    Banner wuwa {
        .gameName = "Wuthering Waves",
        .baseRate = 0.008,
        .softPityStart = 65,
        .softPitySlope = .08,
        .hardPityCap = 80,
        .costPerPull = 160
    };

    Banner hsr {
        .gameName = "Honkai: Star Rail",
        .baseRate = 0.006,
        .softPityStart = 75,
        .softPitySlope = .06,
        .hardPityCap = 90,
        .costPerPull = 160
    };

    constexpr int TOTAL_SIMS = 1000000;
    constexpr int BATCH_SIZE = 1000;

    // returns the number of concurrent threads supported
    
    std::size_t numThreads = std::thread::hardware_concurrency();
    std::cout << "Using " << numThreads << " Threads" << '\n';

    // Testing purposes for elapsed speed
    //std::size_t numThreads = 1;
    
    // defaults to 4
    if (numThreads == 0) {
        numThreads = 4;
    }
    ThreadPool pool(numThreads);

    auto start = std::chrono::high_resolution_clock::now();
    ResultSet wuwaRes = runSimulation(wuwa, TOTAL_SIMS, BATCH_SIZE, pool);
    ResultSet hsrRes = runSimulation(hsr, TOTAL_SIMS, BATCH_SIZE, pool);
    auto end = std::chrono::high_resolution_clock::now();

    std::cout << "Elapsed: "
          << std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count()
          << "ms\n";

    print_save_games(wuwa, wuwaRes);
    print_save_games(hsr, hsrRes);
    
    return 0;
}

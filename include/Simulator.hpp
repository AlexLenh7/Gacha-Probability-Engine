#pragma once
#include <iostream>
#include "Banner.hpp"
#include <random>
#include <vector>
#include "ResultSet.hpp"

// Fixed rng for testing
struct FixedRNG {
    double next() { return 0.05; }
};

// RNG using Mersenne Twister algo > rand()
struct RNG {
    std::mt19937 rng{std::random_device{}()};
    double next() {
        return std::uniform_real_distribution<double>(0.0, 1.0)(rng);
    }
};

// Probability engine takes RNGPolicy as template parameter
// Reduces constant compile RNG calls
template <typename RNGPolicy>
class Simulator {
    private:
        Banner banner;
        RNGPolicy rng;

    public:
        // Constructor: populate config immediately and run rng()
        Simulator(const Banner& config) : banner(config), rng() {}

        int runOnce() {
            int pulls = 0;
            int pityCounter = 0;
            
            while (true) {
                pulls++;
                pityCounter++;
                
                double roll = rng.next();

                double effectiveRate = banner.baseRate;
                // Calculate the soft pity based on base rate and # of pulls
                double bannerRate = banner.baseRate;
                if (pityCounter >= banner.softPityStart) {
                    double excess = pityCounter - banner.softPityStart;
                    effectiveRate = std::min(1.0, banner.baseRate + excess * banner.softPitySlope);
                }

                bool hit = roll < effectiveRate || pityCounter >= banner.hardPityCap;
                if (hit) return pulls;
            }
        }
        // display results
        ResultSet runBatch(int simCount) {
            ResultSet results;
            for (int i = 0; i < simCount; i++) {
                results.record(runOnce());
            }
            return results;
        }
};


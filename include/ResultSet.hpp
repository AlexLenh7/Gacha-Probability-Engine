#pragma once
#include <vector>
#include <string>
#include <optional>

class ResultSet {
public:

    // create a explicit default constructor
    ResultSet() = default;

    // record(int pulls) stores simulation result
    void record(int pulls);

    // merge another ResultSet into this one
    void merge(ResultSet other);

    // returns mean as a double
    double getMean() const;

    // returns int (middle value when sorted)
    int getMedian() const;

    // returns int taking p [0.0, 1.0]
    int getPercentile(double P) const;

    // returns max
    int getMax() const;

    // returns a vector of int
    const std::vector<int>& getHistogram() const;

    // returns number of sims run
    std::size_t size() const;

    // returns rawCounts_
    const std::vector<int>& getRawCounts() const;

    // Bucket width for the histogram e.g. bucket 0 = pulls 1-5
    static constexpr int BUCKET_WIDTH = 5;

private:

    // std::vector<int> rawCounts_ stores every pull count. Unsorted until stats are requested
    std::vector<int> rawCounts_;


    // Cached statistics populated by computeStats()
    // declared mutable so const getters can modify
    mutable std::optional<double> cachedMean_;
    mutable std::optional<int> cachedMedian_;
    mutable std::optional<int> cachedMax_;
    mutable std::vector<int> cachedHistogram_;
    mutable std::vector<int> cachedSorted_;
    mutable bool statsDirty_ = true;

    // computeStats() sorts rawCounts_ and populates all cached fields
    void computeStats() const;

};

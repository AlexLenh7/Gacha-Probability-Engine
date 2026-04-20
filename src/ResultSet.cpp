#include "ResultSet.hpp"
#include <algorithm>
#include <numeric>
#include <stdexcept>

// -----------------------------------------------------------------------------
// ResultSet.cpp — All method implementations.
// -----------------------------------------------------------------------------


// Append pulls to rawCounts_ and invalidate the cache
void ResultSet::record(int pulls) {
    rawCounts_.push_back(pulls);
    statsDirty_ = true;
}

// merge other result sets
void ResultSet::merge(ResultSet other) {
    rawCounts_.insert(rawCounts_.end(), other.rawCounts_.begin(), other.rawCounts_.end());
    statsDirty_ = true;
}

void ResultSet::computeStats() const {

    // if rawCounts_ is empty return early
    if (rawCounts_.empty()) {
        return;
    }
    // in place sort guarantees O(nlogn)
    std::vector<int> sorted = rawCounts_;
    std::sort(sorted.begin(), sorted.end());
    cachedSorted_ = sorted;

    // Computer the mean
    double sum = std::accumulate(sorted.begin(), sorted.end(), 0LL);
    cachedMean_ = sum / sorted.size();

    // Grab the median of the sorted vector
    cachedMedian_ = sorted[sorted.size() / 2];

    // Grab the max after sorting
    cachedMax_ = sorted.back();

    // Build cachedHistogram_
    int numBuckets = ((*cachedMax_ - 1) / BUCKET_WIDTH) + 1;
    cachedHistogram_.assign(numBuckets, 0);

    for (int value : rawCounts_) {
        int bucketIndex = (value - 1) / BUCKET_WIDTH;
        cachedHistogram_[bucketIndex]++;
    }

    // TODO: Set statsDirty_ = false.
    statsDirty_ = false;
}


// each get checks statsDirty_ and calls computeStats() if needed
// Pattern is the same: check dirty, compute, return cached

double ResultSet::getMean() const {
    if (statsDirty_) {
        computeStats();
    }
    return cachedMean_.value();
}

int ResultSet::getMedian() const {
    if (statsDirty_) {
        computeStats();
    }
    return cachedMedian_.value();
}

// Check if p is in [0.0, 1.0] 
int ResultSet::getPercentile(double p) const {
    if (statsDirty_) {
        computeStats();
    }
    if (p < 0 || p > 1.0) {
        throw std::invalid_argument("Percentile must be between 0 and 1");
    }
    return cachedSorted_[static_cast<std::size_t>(p * (cachedSorted_.size() - 1))];
}

int ResultSet::getMax() const {
    if (statsDirty_) {
        computeStats();
    }
    return cachedMax_.value();
}

const std::vector<int>& ResultSet::getHistogram() const {
    if (statsDirty_) {
        computeStats();
    }
    return cachedHistogram_;
}

std::size_t ResultSet::size() const {
    return rawCounts_.size();
}

const std::vector<int>& ResultSet::getRawCounts() const {
    return rawCounts_;
}
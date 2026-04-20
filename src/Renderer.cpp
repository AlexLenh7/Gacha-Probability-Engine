#include "Renderer.hpp"
#include <iomanip>
#include <algorithm>
#include <cmath>

// Implements printStats() and printHistogram()
void Renderer::printStats(const ResultSet& rs, const Banner& banner, std::ostream& out) {

    // Print a header line with the banner name and simulation count
    int totalSims = rs.size();
    std::cout << "=== " << banner.gameName << " Summon Results " << totalSims << " Simulations ===" << '\n';
    
    // Print mean pulls.
    double pulls = rs.getMean();
    std::cout << "Mean pulls to 5 star: " << std::setprecision(1) << std::fixed << pulls << '\n';

    // Print median pulls.
    std::cout << "Median           :  " << rs.getMedian() << '\n';

    // Print 90th percentile.
    std::cout << "90th percentile  :  " << rs.getPercentile(0.90) << '\n';

    // Print max observed.
    std::cout << "Max observed     :  " << rs.getMax() << '\n';

    // Print expected currency cost.
    std::cout << "Expected cost    :  " << rs.getMedian() << " (median)" << '\n';
}


void Renderer::printHistogram(const ResultSet& rs, std::ostream& out) {

    // Get the histogram vector from rs.getHistogram()
    std::vector<int> hist = rs.getHistogram();

    // Get the total simulation count from rs.size()
    double total = rs.size();

    // Find the largest bucket count
    // Dereference the iterator to get the value
    int maxCount = *std::max_element(hist.begin(), hist.end());

    // Print a blank line and a header row before the bars.
    std::cout << '\n'; 

    // loop over each bucket 
    for (int i = 0; i < static_cast<int>(hist.size()); i++) {
        
        // Compute the pull range for this bucket
        int low = i * ResultSet::BUCKET_WIDTH + 1;
        int hi = (i + 1) * ResultSet::BUCKET_WIDTH;
        
        // Compute the bar width and build the string
        int barWidth = static_cast<int>(
            (static_cast<double>(hist[i]) / maxCount) * MAX_BAR_WIDTH
        );
        std::string bar(barWidth, '#');

        // Computer the percentage and print the row
        double pct = (hist[i] / total) * 100.0;
        out << std::right << std::setw(3) << low << "-" << std::setw(3) << hi
        << "  | " << std::left << std::setw(MAX_BAR_WIDTH) << bar
        << " " << std::fixed << std::setprecision(1) << pct << "%\n";
    }
}

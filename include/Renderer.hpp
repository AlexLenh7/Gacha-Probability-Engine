#pragma once
#include "ResultSet.hpp"
#include <iostream>
#include "Banner.hpp"

class Renderer {
public:

    // printStats() prints the summary statistics table
    static void printStats(const ResultSet& rs, const Banner& banner,
                           std::ostream& out = std::cout);

    // printHistogram() prints the ASCII bar chart of pull distribution
    static void printHistogram(const ResultSet& rs, std::ostream& out = std::cout);

private:
    static constexpr int MAX_BAR_WIDTH = 40;
};

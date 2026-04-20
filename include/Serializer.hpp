#pragma once
#include "ResultSet.hpp"
#include "Banner.hpp"
#include <string>
#include <fstream>
#include <iostream>

// Declaration only. Implementation is in Serializer.cpp

class Serializer {
public:

    // Opens path in binary write mode and writes the file layout described above
    static void save(const ResultSet& rs, const Banner& banner,
                     const std::string& path);

    // Opens path in binary read mode and reads the file in the same order it was written
    // Returns the reconstructed ResultSet
    static ResultSet load(const std::string& path);

    // Loads both files, prints a side-by-side comparison of Median, 90th percentile, max, mean
    static void diff(const std::string& pathA, const std::string& pathB,
                     std::ostream& out = std::cout);

    static void report(const std::string& saveDir, std::ostream& out = std::cout);

};

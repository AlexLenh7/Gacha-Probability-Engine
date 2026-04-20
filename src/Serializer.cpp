#include "Serializer.hpp"
#include "Renderer.hpp"
#include <stdexcept>
#include <cstdint>
#include <cmath>
#include <filesystem>

// Implements save(), load(), and diff().

void Serializer::save(const ResultSet& rs, const Banner& banner,
                      const std::string& path) {

    // Open an std::ofstream in binary mode.
    std::ofstream file(path, std::ios::binary);

    // check if the file is empty before writing
    if (!file) {
        throw std::runtime_error("Could not open file: " + path);
    }

    // write pull count 
    std::uint32_t count = static_cast<uint32_t>(rs.size());
    // we can use reinterpret_cast to treat &count as a array of chars
    // allows us to convert uint32_t into chars safe with uint32_t
    file.write(reinterpret_cast<const char*>(&count), sizeof(count));

    // accesss the internal vector 
    const std::vector<int>& vec = rs.getRawCounts();
    // vec.data() returns a pointer to the array we can cast
    file.write(reinterpret_cast<const char*>(vec.data()), vec.size() * sizeof(int));

    int bannerCost = banner.costPerPull;
    file.write(reinterpret_cast<const char*>(&bannerCost), sizeof(bannerCost));

    // Write the banner name as a length of the string
    uint32_t nameLen = banner.gameName.size();
    file.write(reinterpret_cast<const char*>(&nameLen), sizeof(nameLen));
    file.write(banner.gameName.data(), nameLen);

    // std::ofstream's destructor flushes and closes the file handle
}


ResultSet Serializer::load(const std::string& path) {

    // Open an std::ifstream in binary mode.
    std::ifstream file(path, std::ios::binary);

    // file check before reading
    if (!file) {
        throw std::runtime_error("Could not open file: " + path);
    }

    // Read the pull count (uint32_t)
    std::uint32_t count = 0;
    file.read(reinterpret_cast<char*>(&count),sizeof(count));

    // check if num bytes is expected
    if (!(file.gcount() == sizeof(count))) {
        throw std::runtime_error("file is truncataed or corrupt" + path);
    }

    // Read the raw pull counts into a vector
    std::vector<int> counts(count);
    file.read(reinterpret_cast<char*>(counts.data()), count*sizeof(int));    

    // Read banner.costPerPull
    int costPerPull = 0;
    file.read(reinterpret_cast<char*>(&costPerPull), sizeof(costPerPull));

    // Read the banner name:
    uint32_t nameLen = 0;
    file.read(reinterpret_cast<char*>(&nameLen), sizeof(nameLen));
    std::string name(nameLen, '\0');
    file.read(name.data(), nameLen);

    // Build and return a ResultSet from the loaded counts
    ResultSet rs;
    for (int c : counts) {
        rs.record(c);
    }
    return rs;
}


void Serializer::diff(const std::string& pathA, const std::string& pathB,
                      std::ostream& out) {

    // Load both files with Serializer::load()
    ResultSet file_a;
    ResultSet file_b;

    try
    {
        file_a = Serializer::load(pathA);
        file_b = Serializer::load(pathB);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    
    int median_diff = file_b.getMedian() - file_a.getMedian();
    int pct_diff = file_b.getPercentile(0.90) - file_a.getPercentile(0.90);
    double mean_diff = file_b.getMean() - file_a.getMean();
    int max_diff = file_b.getMax() - file_a.getMax();

    out << "Statistic       |       File A        |        File B       | Difference" << '\n';
    out << "----------------+---------------------+---------------------+-----------" << '\n';
    out << "Median          |     " << file_a.getMedian() << "     |     " << file_b.getMedian() << "     |     " << (median_diff >= 0 ? "+" : "") << median_diff << '\n';
    out << "90th pct        |     " << file_a.getPercentile(0.90) << "     |     " << file_b.getPercentile(0.90) << "     |    " << (pct_diff >= 0 ? "+" : "") << pct_diff << '\n';
    out << "Mean            |         " << file_a.getMean() << "          |         " << file_b.getMean() << "          |     " << (mean_diff >= 0 ? "+" : "") << mean_diff << '\n';
    out << "Max             |     " << file_a.getMax() << "     |     " << file_b.getMax() << "     |     " << (max_diff >= 0 ? "+" : "") << max_diff << '\n';
}

// obtain the directory and output all banner results
void Serializer::report(const std::string& dir, std::ostream& output) {
    std::vector<std::pair<std::string, ResultSet>> results;

    
    for (const auto & entry : std::filesystem::directory_iterator(dir)) {
        if (entry.path().extension() != ".sim") continue;
        
        // grab the name of the file
        std::string name = entry.path().stem().string();

        // load the file into the result set
        ResultSet file = Serializer::load(entry.path().string());
        
        // 
        results.emplace_back(name, std::move(file));
    }

    
    output << std::left << std::setw(22) << "Banner"
        << std::setw(10) << "Median"
        << std::setw(10) << "90th pct"
        << std::setw(10) << "Mean"
        << std::setw(10) << "Max" << "\n";
    output << std::string(62, '-') << "\n";

    for (auto& [name, rs] : results) {
        output << std::left  << std::setw(22) << name
            << std::setw(10) << rs.getMedian()
            << std::setw(10) << rs.getPercentile(0.90)
            << std::fixed << std::setprecision(1)
            << std::setw(10) << rs.getMean()
            << std::setw(10) << rs.getMax() << "\n";
    }
}
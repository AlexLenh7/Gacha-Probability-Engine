#pragma once
#include <string>

//  fields describing a gacha banner's rules: 
//  base drop rate, soft pity start, soft pity slope, hard pity cap, name, and cost per pull.
struct Banner {
    std::string gameName;
    double baseRate;
    int softPityStart;
    double softPitySlope;
    int hardPityCap;
    int costPerPull;
};



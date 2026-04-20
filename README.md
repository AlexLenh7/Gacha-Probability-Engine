# Gacha Probability Engine

A Monte Carlo simulation engine that models gacha pity systems in C++17.
Runs parallel simulations via a thread pool, computes pull distributions,
and serializes results for cross-banner comparison.

## Requirements

```
- C++ Compiler
- C++17
- CMake
```

## Build

```
git clone https://github.com/AlexLenh7/Gacha-Probability-Engine.git
cd Gacha-Probability-Engine

mkdir build
cd build
cmake ..
cmake --build . --config Debug
cmake --build . --config Release

Or run from build directory:
Release\gacha-engine.exe
```

## Sample Output

```
=== Wuthering Waves Summon Results 1000000 Simulations ===
Mean pulls to 5 star: 53.2
Median           :  67
90th percentile  :  71
Max observed     :  78
Expected cost    :  67 (median)

  1-  5  | ###                                      3.9%
  6- 10  | ###                                      3.8%
 11- 15  | ###                                      3.6%
 16- 20  | ###                                      3.5%
 21- 25  | ##                                       3.3%
 26- 30  | ##                                       3.2%
 31- 35  | ##                                       3.1%
 36- 40  | ##                                       2.9%
 41- 45  | ##                                       2.9%
 46- 50  | ##                                       2.8%
 51- 55  | ##                                       2.7%
 56- 60  | ##                                       2.5%
 61- 65  | ##                                       2.4%
 66- 70  | ######################################## 45.8%
 71- 75  | ###########                              13.4%
 76- 80  |                                          0.1%
Banner                Median    90th pct  Mean      Max
--------------------------------------------------------------
Wuthering Waves       67        71        53.2      78
```

## Project Structure

```
gacha-engine/
├── include/
│   ├── Banner.hpp        # POD config struct         — header only
│   ├── Simulator.hpp     # Template simulation class — header only (required)
│   ├── ThreadPool.hpp    # Thread pool declaration   — has .cpp
│   ├── ResultSet.hpp     # Stats aggregation decl.   — has .cpp
│   ├── Renderer.hpp      # ASCII output declaration  — has .cpp
│   └── Serializer.hpp    # Binary I/O declaration    — has .cpp
├── src/
│   ├── main.cpp
│   ├── ThreadPool.cpp
│   ├── ResultSet.cpp
│   ├── Renderer.cpp
│   └── Serializer.cpp
├── saves/                # Generated .sim output files
└── CMakeLists.txt
```

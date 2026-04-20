cmake_minimum_required(VERSION 3.16)
project(gacha-engine CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# -----------------------------------------------------------------------------
# Compiler warnings and sanitizers
#
# TODO: These are already filled in — understand what each flag does:
#
# -Wall          : enables most common warnings
# -Wextra        : enables extra warnings Wall doesn't cover
# -Wpedantic     : warns on non-standard extensions
# -Wconversion   : warns when a value is implicitly narrowed (e.g. double->int)
# -Wshadow       : warns when a local variable shadows an outer-scope variable
#
# The sanitizer flags (Debug build only) instrument the binary to catch bugs:
# -fsanitize=address : detects heap/stack buffer overflows, use-after-free
# -fsanitize=thread  : detects data races between threads
#
# NOTE: address and thread sanitizers cannot be used at the same time.
#       Use address sanitizer first (catches more bugs), switch to thread
#       sanitizer once the memory is clean.
# -----------------------------------------------------------------------------

# Check if we are using Microsoft Visual C++
if(MSVC)
    # MSVC uses /W4 for high-level warnings
    set(WARNING_FLAGS "/W4") 
    set(CMAKE_CXX_FLAGS_DEBUG "/Zi /Od ${WARNING_FLAGS}")
    set(CMAKE_CXX_FLAGS_RELEASE "/O2 ${WARNING_FLAGS}")
else()
    # GCC/Clang (Linux, Mac, or MinGW)
    set(WARNING_FLAGS "-Wall -Wextra -Wpedantic -Wconversion -Wshadow")
    set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 ${WARNING_FLAGS} -fsanitize=address")
    set(CMAKE_CXX_FLAGS_RELEASE "-O3 ${WARNING_FLAGS}")
endif()

# Default to Debug if not specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# -----------------------------------------------------------------------------
# Source files
# TODO: If you add any new .cpp files, add them to this list.
# -----------------------------------------------------------------------------

set(SOURCES
    src/main.cpp
    src/ThreadPool.cpp
    src/ResultSet.cpp
    src/Renderer.cpp
    src/Serializer.cpp
)

add_executable(gacha-engine ${SOURCES})

# -----------------------------------------------------------------------------
# Include path — lets you write #include "Banner.hpp" instead of
# #include "../include/Banner.hpp" in every .cpp file.
# -----------------------------------------------------------------------------

target_include_directories(gacha-engine PRIVATE include)

# -----------------------------------------------------------------------------
# Threads — REQUIRED on Linux/Mac for std::thread to link correctly.
#
# std::thread is implemented on top of pthreads on POSIX systems.
# Without this, your code compiles but the linker throws:
#   undefined reference to `pthread_create`
#
# find_package(Threads) locates the platform's thread library.
# Threads::Threads is the imported target that adds the right linker flags.
# -----------------------------------------------------------------------------

find_package(Threads REQUIRED)
target_link_libraries(gacha-engine PRIVATE Threads::Threads)

# Create saves directory next to the executable at build time
add_custom_command(TARGET gacha-engine POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory
    $<TARGET_FILE_DIR:gacha-engine>/../saves
)

# -----------------------------------------------------------------------------
# Build instructions (run from the project root):
#
# Windows (MSVC) — open "Developer Command Prompt for VS" or use CMake GUI:
#   mkdir build
#   cd build
#   cmake ..
#   cmake --build . --config Debug
#   cmake --build . --config Release
#
#   Run:
#   Release\gacha-engine.exe
# -----------------------------------------------------------------------------
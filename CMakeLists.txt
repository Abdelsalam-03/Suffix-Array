cmake_minimum_required(VERSION 3.14)
project(SuffixArray LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(SuffixArray
    src/main.cpp
    src/SuffixArray.cpp
    src/MergeSort.cpp
    src/PrefixRanks.cpp
    src/RankUpdates.cpp
)

target_include_directories(SuffixArray PRIVATE include)

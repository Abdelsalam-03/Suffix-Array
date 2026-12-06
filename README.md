# Suffix Array Assignment

This C++17 starter project provides the module declarations, implementation stubs, a shared driver, and CMake setup. Each algorithm module has one owner. [Team split](docs/TEAM_SPLIT.md)

## Build the skeleton

From the project directory in PowerShell, configure and build with CMake.

```powershell
cmake -S . -B build
cmake --build build --config Debug
```

The command below uses the Visual Studio build. For a single-configuration generator such as Ninja, use `./build/SuffixArray.exe`.

```powershell
'banana' | .\build\Debug\SuffixArray.exe
```

The shared driver reads one line, calls `BuildSuffixArray`, and prints the final zero-based suffix indices after the builder's rank snapshots. While the builder is a stub, nonempty input reports that the suffix array is incomplete.

## Assignment requirements

Implement prefix doubling in `O(n log² n)` time with two manual merge sorts per round. Print the inverse suffix-array snapshot after each round and the suffix array at the end.

Use raw arrays, explicit types, and follow the coding style.

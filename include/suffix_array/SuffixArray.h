// Person #4

#pragma once

#include <cstddef>
#include <iosfwd>

// The caller provides space for length suffix indices.
// Person #4
void BuildSuffixArray(const char* text, std::size_t length, std::size_t* suffixArray,
                      std::ostream& snapshots);

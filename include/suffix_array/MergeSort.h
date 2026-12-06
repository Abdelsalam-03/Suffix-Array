// Person #2

#pragma once

#include <cstddef>

#include "suffix_array/SuffixRow.h"

// Both sorts use a separate scratch array of length rows.
// Person #2
void MergeSortByTag(SuffixRow* rows, SuffixRow* scratch, std::size_t length);

// Person #2
void MergeSortById(SuffixRow* rows, SuffixRow* scratch, std::size_t length);

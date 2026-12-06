// Person #3

#pragma once

#include "suffix_array/SuffixRow.h"

// Rows are in tag order. Equal tags receive the same new r1.
// Person #3
void AssignNewRanks(SuffixRow* rows, std::size_t length);

// Rows are in suffix-index order. prefixLength is the length ranked by r1.
// Person #3
void RefreshSecondRanks(SuffixRow* rows, std::size_t length, std::size_t prefixLength);

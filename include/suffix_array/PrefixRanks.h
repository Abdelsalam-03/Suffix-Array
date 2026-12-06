// Person #1

#pragma once

#include "suffix_array/SuffixRow.h"

// Fill the rows in suffix-index order with the initial one-character ranks.
// Person #1
void InitializePrefixRanks(const char* text, std::size_t length, SuffixRow* rows);

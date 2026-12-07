// Person #4
#include "suffix_array/SuffixArray.h"
#include <cstddef>
#include <ostream>
#include "suffix_array/MergeSort.h"
#include "suffix_array/PrefixRanks.h"
#include "suffix_array/RankUpdates.h"
#include "suffix_array/SuffixRow.h"

namespace
{
    void PrintInverseRanks(const SuffixRow* rows, std::size_t length, std::size_t round,
                           std::size_t prefixLength, std::ostream& output)
    {
        output << "Inverse after round " << round
               << " (prefix length " << prefixLength << "):";

        for (std::size_t i = 0; i < length; i++)
        {
            output << ' ' << rows[i].r1;
        }

        output << '\n';
    }
}

void BuildSuffixArray(const char* text, std::size_t length, std::size_t* suffixArray,
                      std::ostream& snapshots)
{
    if (length == 0) return;

    SuffixRow* rows = new SuffixRow[length];
    SuffixRow* scratch = new SuffixRow[length];

    InitializePrefixRanks(text, length, rows);

    RefreshSecondRanks(rows, length, 1);

    std::size_t prefixLength = 2;
    std::size_t round = 1;

    while (prefixLength < length)
    {
        MergeSortByTag(rows, scratch, length);
        AssignNewRanks(rows, length);

        MergeSortById(rows, scratch, length);
        RefreshSecondRanks(rows, length, prefixLength);

        PrintInverseRanks(rows, length, round, prefixLength, snapshots);

        prefixLength *= 2;
        round++;
    }
    
    MergeSortByTag(rows, scratch, length);
    AssignNewRanks(rows, length);

    std::ptrdiff_t firstRank = rows[0].r1;
    for (std::size_t i = 0; i < length; i++)
    {
        std::size_t rank = static_cast<std::size_t>(rows[i].r1 - firstRank);
        suffixArray[rank] = rows[i].id;
    }

    delete[] scratch;
    delete[] rows;
}

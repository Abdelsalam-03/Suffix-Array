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
    // Print the current rank of every suffix, indexed by suffix position.
    // This is the inverse-rank snapshot for the prefix length just ranked.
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

// Person #4
void BuildSuffixArray(const char* text, std::size_t length, std::size_t* suffixArray,
                      std::ostream& snapshots)
{
    if (length == 0) return;

    SuffixRow* rows = new SuffixRow[length];
    SuffixRow* scratch = new SuffixRow[length];

    InitializePrefixRanks(text, length, rows);

    // Combine the one-character ranks into the initial two-character tags.
    // Rebuilding r2 here keeps the loop independent of whether
    // InitializePrefixRanks already filled it in.
    RefreshSecondRanks(rows, length, 1);

    std::size_t prefixLength = 2;
    std::size_t round = 1;

    // Each round turns tags that describe prefixLength characters into tags
    // that describe 2 * prefixLength characters.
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

    // The tags now describe at least the whole string, so one final tag sort
    // gives the suffix order. AssignNewRanks turns that order into final ranks.
    MergeSortByTag(rows, scratch, length);
    AssignNewRanks(rows, length);

    // Invert the final ranks: rank -> suffix index. Subtracting the first rank
    // keeps this correct whether the ranks start at 0 or at 1.
    std::ptrdiff_t firstRank = rows[0].r1;
    for (std::size_t i = 0; i < length; i++)
    {
        std::size_t rank = static_cast<std::size_t>(rows[i].r1 - firstRank);
        suffixArray[rank] = rows[i].id;
    }

    delete[] scratch;
    delete[] rows;
}

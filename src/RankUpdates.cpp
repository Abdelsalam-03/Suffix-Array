#include "suffix_array/RankUpdates.h"

void AssignNewRanks(SuffixRow *rows, std::size_t length)
{
    if (length == 0)
        return;

    std::ptrdiff_t prevR1 = rows[0].r1;
    std::ptrdiff_t prevR2 = rows[0].r2;
    std::ptrdiff_t rank = 0;
    rows[0].r1 = rank;

    for (std::size_t i = 1; i < length; ++i)
    {
        std::ptrdiff_t curR1 = rows[i].r1;
        std::ptrdiff_t curR2 = rows[i].r2;

        if (curR1 != prevR1 || curR2 != prevR2)
            ++rank;

        rows[i].r1 = rank;
        prevR1 = curR1;
        prevR2 = curR2;
    }
}

void RefreshSecondRanks(SuffixRow *rows, std::size_t length, std::size_t prefixLength)
{
    for (std::size_t i = 0; i < length; ++i)
    {
        std::size_t next = i + prefixLength;

        if (next < length)
            rows[i].r2 = rows[next].r1;
        else
            rows[i].r2 = -1;
    }
}
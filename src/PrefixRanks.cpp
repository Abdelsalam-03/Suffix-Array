// Person #1

#include "suffix_array/PrefixRanks.h"

// Person #1
void InitializePrefixRanks(const char* text, std::size_t length, SuffixRow* rows)
{
    for (std::size_t i = 0; i < length; i++)
    {
        rows[i].id = i;
        rows[i].r1 = static_cast<unsigned char>(text[i]);
        rows[i].r2 = -1;
        if (i + 1 < length)
        {
            rows[i].r2 = static_cast<unsigned char>(text[i + 1]);
        }
    }
}

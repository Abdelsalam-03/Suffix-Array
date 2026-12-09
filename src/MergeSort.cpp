#include "suffix_array/MergeSort.h"

bool tagComparator(const SuffixRow &l, const SuffixRow &r)
{
    if (l.r1 != r.r1)
        return l.r1 < r.r1;
    return l.r2 < r.r2;
}

bool idComparator(const SuffixRow &l, const SuffixRow &r)
{
    return l.id < r.id;
}

void merge(SuffixRow *rows,
           SuffixRow *scratch,
           std::size_t begin,
           std::size_t middle,
           std::size_t end,
           bool (*comp)(const SuffixRow &, const SuffixRow &))
{
    std::size_t left = begin;
    std::size_t right = middle;
    std::size_t cur = begin;
    while (left < middle)
    {
        if (right == end)
        {
            break;
        }
        if (comp(rows[left], rows[right]))
        {
            scratch[cur] = rows[left];
            ++left;
        }
        else
        {
            scratch[cur] = rows[right];
            ++right;
        }
        ++cur;
    }
    while (left < middle)
    {
        scratch[cur] = rows[left];
        ++left;
        ++cur;
    }
    while (right < end)
    {
        scratch[cur] = rows[right];
        ++right;
        ++cur;
    }
    for (std::size_t i = begin; i < end; i++)
    {
        rows[i] = scratch[i];
    }
}

void mergeSort(SuffixRow *rows,
               SuffixRow *scratch,
               std::size_t begin,
               std::size_t end,
               bool (*comp)(const SuffixRow &, const SuffixRow &))
{
    if ((end - begin) < 2)
        return;

    std::size_t mid = begin + (end - begin) / 2;
    mergeSort(rows, scratch, begin, mid, comp);
    mergeSort(rows, scratch, mid, end, comp);
    merge(rows, scratch, begin, mid, end, comp);
}

void MergeSortByTag(SuffixRow *rows, SuffixRow *scratch, std::size_t length)
{
    mergeSort(rows, scratch, 0, length, tagComparator);
}

void MergeSortById(SuffixRow *rows, SuffixRow *scratch, std::size_t length)
{
    mergeSort(rows, scratch, 0, length, idComparator);
}
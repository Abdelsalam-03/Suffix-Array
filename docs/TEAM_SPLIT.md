# Team split

Each algorithm module has a single owner. Agree on the shared declarations before implementing, and route interface changes through the owner of the affected header.

| Member | Algorithm responsibility | Owned files |
| --- | --- | --- |
| Member 1 | Define the suffix row and initialize the rows in suffix-index order with rank tags based on one-character prefixes. | `include/suffix_array/SuffixRow.h`<br>`include/suffix_array/PrefixRanks.h`<br>`src/PrefixRanks.cpp` |
| Member 2 | Implement both manual merge-sort functions. `MergeSortByTag` sorts lexicographically by `(r1, r2)`, and `MergeSortById` sorts by ascending original suffix index. | `include/suffix_array/MergeSort.h`<br>`src/MergeSort.cpp` |
| Member 3 | Implement both rank-update scans. Assign new `r1` values to tag-sorted rows and refresh `r2` once the rows are back in suffix-index order. | `include/suffix_array/RankUpdates.h`<br>`src/RankUpdates.cpp` |
| Member 4 | Implement the doubling loop, manage the row and scratch arrays, print the inverse-rank snapshots, and invert the final ranks to write the suffix array. | `include/suffix_array/SuffixArray.h`<br>`src/SuffixArray.cpp` |

Use the prewritten `src/main.cpp` as the shared driver. CMake, `.gitignore`, and the project documentation are also starter files. The four member assignments cover the algorithm modules in the table.

## Module contracts

- `InitializePrefixRanks` fills one row per suffix. Each row carries its original suffix index and a tag `(r1, r2)`. A missing second half uses rank `-1`.
- Each doubling round calls `MergeSortByTag` and `MergeSortById` once. Each call performs a full merge sort. The functions share the split and merge logic and use a separate scratch array with room for the same number of rows.
- `AssignNewRanks` receives tag-sorted rows and gives equal tags the same new rank. `RefreshSecondRanks` receives suffix-index-ordered rows and the prefix length represented by the current `r1`.
- `BuildSuffixArray` receives the input bytes, their length, a caller-provided output array with room for one index per suffix, and a stream for the snapshots.

// std::__unguarded_partition(unsigned long* first, unsigned long* last, unsigned long pivot, CBankFile::CompareDataOffset comp) -- STLport quicksort partition of a bank's entry indices around a pivot index, ordered by each entry's data offset (packed array or runtime record); returns the split point
// Leaf: ??$__unguarded_partition@PAKKVCompareDataOffset@CBankFile@@@std@@YIPAKPAK0KVCompareDataOffset@CBankFile@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D2ED0, 234 bytes (+ int3 padding), `ret 8` (__fastcall: first in ecx,
// last in edx, the pivot index and the one-pointer comparator by value on the stack -- the SGI/STLport algorithm TUs
// are /Gr). Caller: 0x009D490A (__introsort_loop of the CBankFile entry sort; __final_insertion_sort is 0x009D3ED0).
// Callee: 0x00A629F0 CPackedUIntArray::operator[](unsigned long) (four inlined GetEntryDataOffset reads).
// Identity: catalogued as "CBankFile_QuicksortPartition" (descriptive); the body is STLport's __unguarded_partition
// (Hoare partition, single iterator result) instantiated for CBankFile::CompareDataOffset.
// Layout: retail CBankFile model of the landed siblings 0x009D2FC0 / 0x009D3B90 / 0x009D3750 (RuntimeData +0x20,
// 12-byte records with DataOffset +0; PackedDataOffset +0x38, packed when its Size word, +4, is non-zero);
// engine/CBankFile.h's default layout disagrees with the bytes.
// Shape: `first` and `last` live in the two `sub esp,8` frame words, the bank in esi, the pivot in ebp; each comparison
// inlines GetEntryDataOffset twice (left operand first); the `--last` loop reads *last before the pivot's offset;
// iter_swap moves both elements through eax/edi; unsigned `<` (`jae` / `jb`).
// Written out by the unit of 0x009CC640.
#include "../src/compiled/00/9c/CompareDataOffset_operator_009cc640.cpp"

// std::__unguarded_linear_insert(unsigned long* last, unsigned long value, CBankFile::CompareDataOffset comp) -- SGI insertion-sort step over a bank's entry indices, ordered by each entry's data offset (packed or from the runtime record)
// Leaf: ??$__unguarded_linear_insert@PAKKVCompareDataOffset@CBankFile@@@std@@YIXPAKKVCompareDataOffset@CBankFile@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D2FC0, 127 bytes (+1 int3), __fastcall (/Gr algorithm TU: `last` in ecx,
// `value` in edx, the one-pointer comparator by value on the stack), ret 4.
// The catalog label (CBankFile::InsertionSort_PackedEntry) describes it; the body is the SGI STL helper
// instantiated for the CBankFile entry sort (GOTCHAS: the retail algorithms are SGI and their TUs use /Gr).
// Callee: CPackedUIntArray::operator[] 0x00A629F0.
// Layout: the comparator holds the bank; retail CBankFile layout of the landed rows: RuntimeData +0x20
// (12-byte records, DataOffset +0), PackedDataOffset +0x38 (packed when its Size word, +4, is non-zero).
// Shape: `next = last - 1` in ebx, `last` and `value` spilled to the frame (two words), the comparator's
// GetEntryDataOffset inlined twice (value first, then *next, read into edi before the packed test), the
// unsigned `<` (`jae` exits), the element moved through eax and `last` re-pointed via the frame slot.
// Written out by the unit of 0x009CC640.
#include "../src/compiled/00/9c/CompareDataOffset_operator_009cc640.cpp"

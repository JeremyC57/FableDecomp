// std::__push_heap(unsigned long* first, int hole, int top, unsigned long val, CBankFile::CompareDataOffset pred) -- percolate a bank entry index up a max-heap ordered by each entry's data offset (packed or from the runtime record)
// Leaf: ??$__push_heap@PAKHKVCompareDataOffset@CBankFile@@@std@@YIXPAKHHKVCompareDataOffset@CBankFile@@@Z
// Retail: Fable.exe @ 0x009D3040, 192 bytes incl. int3 padding (/O2). Called from the landed _Adjust_heap
// @ 0x009D3750 (same instantiation). Callee: CPackedUIntArray::operator[] 0x00A629F0 (landed).
// Shape: STLport `__push_heap` (`hole > top` test, rotated loop) over plain entry indices; the
// comparator (Ego_r.pdb CBankFile::CompareDataOffset { CBankFile* BankFile; }) is inlined: each side's
// offset is the bank's packed offset (1-based: `index - 1`) when PackedDataOffset.Size is non-zero,
// else RuntimeData[index].DataOffset; the first offset is parked in the comparator's own (dead)
// argument slot and the compare is UNSIGNED (`jae`). Each exit path stores `val` on its own (three
// `ret 0Ch` tails). Layout: engine/CBankFile.h with FABLE_RETAIL_BANK_FILE (retail 12-byte CArrays):
// RuntimeData +0x20 (12-byte CRuntimeData, DataOffset first), PackedDataOffset +0x38 (CPackedUIntArray:
// PackedInts +0, Size +4); the accessors are those of the landed CompareDataOffset::operator() 0x009CC640.
// /Gr: first=ecx, hole=edx; `ret 0Ch` = top + val + the one-pointer comparator.
// Flags: /Gr
// Written out by the unit of 0x009CC640.
#include "../src/compiled/00/9c/CompareDataOffset_operator_009cc640.cpp"

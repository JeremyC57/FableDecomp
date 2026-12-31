// std::__adjust_heap(unsigned long*, long, long, unsigned long, CBankFile::CompareDataOffset) -- STLport heap sift-down of a bank's entry indices ordered by each entry's data offset (packed or from the runtime record), then _Push_heap @ 0x009D3040
// Leaf: ??$__adjust_heap@PAKHKVCompareDataOffset@CBankFile@@@std@@YIXPAKHHKVCompareDataOffset@CBankFile@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009d3750, 186 bytes (`ret 0Ch`).
// Callees: CPackedUIntArray::operator[] 0x00A629F0, __push_heap 0x009D3040 (manifest:
// __push_heap<unsigned long*,int,unsigned long,CBankFile::CompareDataOffset>).
// first in ecx, hole in edx (link-time __fastcall); bottom, the index value and the one-pointer
// comparator by value on the stack.
// Layout: the comparator holds the bank; the retail CBankFile layout of the landed sibling
// __unguarded_linear_insert 0x009D2FC0 (same comparator): RuntimeData +0x20 (12-byte records,
// DataOffset +0), PackedDataOffset +0x38 (packed when its Size word, +4, is non-zero).
// engine/CBankFile.h's default (Ego_r) layout puts these at +0x28/+0x48 and disagrees with the
// bytes, so the local retail model of 0x009D2FC0 is reused.
// Shape: STLport 4.6 `__adjust_heap`; GetEntryDataOffset inlined twice (right child first, its
// result parked in the comparator's own argument slot `[esp+24h]`), the unsigned `jae`; `top` and
// `hole` live in the two `sub esp,8` frame words.
// Flags: /Gr
// Written out by the unit of 0x009CC640.
#include "../src/compiled/00/9c/CompareDataOffset_operator_009cc640.cpp"

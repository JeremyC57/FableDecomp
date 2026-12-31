// std::__partial_sort(unsigned long* first, unsigned long* middle, unsigned long* last, unsigned long*, CBankFile::CompareDataOffset comp) -- introsort depth-limit fallback of a bank's entry-index sort: heap the prefix, pop every index whose data offset is lower from the rest into it, then heap-sort the prefix
// Leaf: ??$__partial_sort@PAKKVCompareDataOffset@CBankFile@@@std@@YIXPAK000VCompareDataOffset@CBankFile@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D4620, 168 bytes (+ int3 padding), `ret 0Ch` (/Gr algorithm TU: first
//   in ecx, middle in edx; last, the value-type tag pointer and the one-pointer comparator on the stack).
// Identity: called by the __introsort_loop @ 0x009D48C0 (`partial_sort(first, last, last, comp)`) of the CBankFile entry
//   sort (CBankFile::CompareDataOffset, Ego_r.pdb; landed relatives __unguarded_partition 0x009D2ED0, __adjust_heap
//   0x009D3750, __push_heap 0x009D3040, __insertion_sort 0x009D3B90, __final_insertion_sort 0x009D3ED0). The catalog
//   label "heapsort_and_extract_min" is descriptive.
// Callees: __make_heap(first, middle, comp, _Tp*, _Distance*) @ 0x009D3CF0 (`push 0` x2), CPackedUIntArray::operator[]
//   @ 0x00A629F0 (the inlined GetEntryDataOffset), __adjust_heap @ 0x009D3750, sort_heap @ 0x009D42B0.
// Layout: the retail CBankFile model of the landed siblings (RuntimeData +0x20, 12-byte records with DataOffset +0;
//   PackedDataOffset +0x38, packed when its Size word, +4, is non-zero); engine/CBankFile.h's default layout disagrees.
// Shape: STLport make_heap / __pop_heap inline; the comparator inline (left offset parked in the comparator's dead
//   argument slot, the bank in esi); `middle` spilled to the `push ecx` word because `i` takes ebx.
// Written out by the unit of 0x009CC640.
#include "../src/compiled/00/9c/CompareDataOffset_operator_009cc640.cpp"

// std::sort_heap(unsigned long* first, unsigned long* last, CompareDataOffset comp) -- STLport heap-sort tail of a bank's entry indices by data offset: pop the heap root to the back until one element remains
// Leaf: ??$sort_heap@PAKVCompareDataOffset@CBankFile@@@std@@YIXPAK0VCompareDataOffset@CBankFile@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D42B0, 78 bytes (+ int3 padding to 80), `__fastcall` (/Gr algorithm TU: first in
//   ecx, last in edx, the 4-byte comparator on the stack), `ret 4`.
// Identity (proven): _RandomAccessIterator = unsigned long*, _Compare = CompareDataOffset. its callee 0x009D3750 is the landed __adjust_heap over entry indices with CBankFile::CompareDataOffset and its caller the __partial_sort 0x009D4620 of the same sort (whose __introsort_loop 0x009D48C0 is landed); catalog binding ??$sort_heap@PAKUCompareDataOffset@@@std@@..., which this source defines.
// Label: the manifest's "_Sort_heap<long*>" is propagated across byte-identical bodies (family H008: seven rows that differ only in
//   their call displacement; retail has no identical-code folding, so each address is one instantiation).
// Callee: __adjust_heap(first, 0, len, val, comp) @ 0x009D3750 (this instantiation's own COMDAT, __fastcall `ret 0Ch`).
// Shape: STLport 4.6 `while (last - first > 1) pop_heap(first, last--, comp);` with pop_heap / __pop_heap_aux / __pop_heap
//   inline (the landed sort_heap 0x0097B2C0 model): `*(last - 1)` is read into the value before `*(last - 1) = *first`, the
//   comparator word is cached in ebx and pushed straight from it.
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#define FABLE_RETAIL_CBANKFILE_COMPAREDATAOFFSET_ONE
#include "engine/CBankFile.h"
#include "stlport/fable_containers.h"
typedef CBankFile::CompareDataOffset TComp;
template void __fastcall std::sort_heap(unsigned long*, unsigned long*, TComp);

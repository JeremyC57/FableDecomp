// std::__introsort_loop(unsigned long* first, unsigned long* last, unsigned long*, int depth_limit, CBankFile::CompareDataOffset comp) -- introsort recursion of a bank's entry-index sort by data offset: median-of-three partition until 16 indices remain, partial (heap) sort when the depth budget runs out
// Leaf: ??$__introsort_loop@PAKKHVCompareDataOffset@CBankFile@@@std@@YIXPAK00HVCompareDataOffset@CBankFile@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D48C0, 136 bytes, `ret 0Ch` (/Gr algorithm TU: first in ecx, last in
//   edx; the value-type tag pointer, the depth limit and the one-pointer comparator on the stack).
// Identity: called by the CBankFile entry sort 0x009D06DA (`__lg(n) * 2`) and recursively by itself; comparator
//   CBankFile::CompareDataOffset (Ego_r.pdb; the landed relatives 0x009D2ED0 / 0x009D3750 / 0x009D3ED0 hold the model).
//   The catalog label "introsort_partial_uint_quicksort" is descriptive.
// Callees: __median(a, b, c, comp) @ 0x009D2E40 (out of line: the inlined GetEntryDataOffset is too big for six
//   copies), __unguarded_partition(first, last, *median, comp) @ 0x009D2ED0 (landed), __partial_sort(first, last,
//   last, (_Tp*)0, comp) @ 0x009D4620 (this chunk), itself.
// Shape: the shape of the turning-animation loop 0x0087E530: `while (last - first > 16)`, the comparator push hoisted
//   above the depth test, `--depth_limit` written back to its argument slot, `last = cut`.
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_STLP_MEDIAN_DECL_PASS32
#define FABLE_RETAIL_CBANKFILE_COMPAREDATAOFFSET_ONE
#include "engine/CBankFile.h"
#include "stlport/fable_containers.h"
typedef CBankFile::CompareDataOffset TComp;
template void __fastcall std::__introsort_loop(unsigned long*, unsigned long*, unsigned long*, int, TComp);

// std::__final_insertion_sort(unsigned long* first, unsigned long* last, CBankFile::CompareDataOffset comp) -- STLport introsort tail over a bank's entry indices: more than 16 elements -> insertion-sort the first 16, then unguarded linear inserts for the rest; otherwise one insertion sort
// Leaf: ??$__final_insertion_sort@PAKVCompareDataOffset@CBankFile@@@std@@YIXPAK0VCompareDataOffset@CBankFile@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D3ED0, 75 bytes, `ret 4` (__fastcall: first in ecx, last in edx, the
// one-pointer comparator by value on the stack -- the SGI/STLport algorithm TUs are /Gr).
// Callers: 0x009D06E4 and 0x009D498A (the CBankFile entry sort by data offset).
// Callees: 0x009D3B90 __insertion_sort (landed STL_insertionsort_009d3b90) and 0x009D2FC0 __unguarded_linear_insert
// (landed global_unguardedlinearinsert_009d2fc0), both instantiated for CBankFile::CompareDataOffset.
// Identity: catalogued as "CBankFile_IntroSort" (descriptive); the shape is STLport's __final_insertion_sort with
// __stl_threshold = 16 and __unguarded_insertion_sort(_aux) inlined (the `_Tp*` value-type tag vanishes).
// Shape: the element count test `last - first > 16` is strength-reduced to the byte difference `and eax,-4 ; cmp eax,40h`;
// the loop is a for (test before the first pass); the comparator is re-pushed from its own argument slot.
// Layout: the comparator holds the bank (retail CBankFile model of the landed siblings; only its pointer is passed here).
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#define FABLE_RETAIL_STLP_FINAL_INSERTION_SORT_BODY
#define FABLE_RETAIL_CBANKFILE_COMPAREDATAOFFSET_ONE
#include "engine/CBankFile.h"
#include "stlport/fable_containers.h"
typedef CBankFile::CompareDataOffset TComp;
template void __fastcall std::__final_insertion_sort(unsigned long*, unsigned long*, TComp);

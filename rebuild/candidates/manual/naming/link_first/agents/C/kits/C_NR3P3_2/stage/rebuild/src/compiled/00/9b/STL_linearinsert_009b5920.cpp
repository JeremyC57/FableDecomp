// std::__linear_insert(pair<unsigned long, long>* first, pair<unsigned long, long>* last, pair<unsigned long, long> val, CKeyPairCompareLess<unsigned long, long> comp) -- STLport insertion-sort step over 8-byte map entries: a new minimum shifts the prefix up one slot, anything else goes through the unguarded insert
// Leaf: ??$__linear_insert@PAU?$pair@KJ@std@@U12@V?$CKeyPairCompareLess@KJ@@@std@@YIXPAU?$pair@KJ@0@0U10@V?$CKeyPairCompareLess@KJ@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009B5920, 99 bytes, `ret 0Ch`: `__fastcall` (/Gr algorithm TU: first in ecx, last in
// edx, the 8-byte value and the empty comparator on the stack). Catalog name "Insertion_Sort_InsertElement_Pair8byte"
// (descriptive). Caller 0x009B69CB (the __insertion_sort); callee __unguarded_linear_insert @ 0x009B1AA0 (a sibling instantiation).
// Element: pair<unsigned long, long> (CVectorMap entry); CKeyPairCompareLess compares the keys only (unsigned: jae).
// Shape: STLport 4.6 verbatim. copy_backward of a non-trivial-assign pair (user copy ctor => __false_type) goes through
// __copy_backward(first, last, result, random_access_iterator_tag(), (int*)0) = the counted `for (n = last - first;
// n > 0; --n) *--result = *--last;` loop, inlined; the else arm copy-constructs val into the callee's argument area.
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_STLP_SORT_COPY_BACKWARD_AUX_INLINE
#define FABLE_RETAIL_CVECTORMAP_SORT
#include <new>
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
template void __fastcall std::__linear_insert<std::pair<unsigned long, long>*, std::pair<unsigned long, long>, CKeyPairCompareLess<unsigned long, long> >(std::pair<unsigned long, long>*, std::pair<unsigned long, long>*, std::pair<unsigned long, long>, CKeyPairCompareLess<unsigned long, long>);

// std::__unguarded_linear_insert(pair<unsigned long, unsigned long>* last, pair<unsigned long, unsigned long> val, CKeyPairCompareLess<unsigned long, unsigned long> comp) -- STLport insertion-sort inner step: shift larger entries up one slot until val's key fits, then store val
// Leaf: ??$__unguarded_linear_insert@PAU?$pair@KK@std@@U12@V?$CKeyPairCompareLess@KK@@@std@@YIXPAU?$pair@KK@0@U10@V?$CKeyPairCompareLess@KK@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009B1B00, 51 bytes (+ int3 padding), `ret 0Ch`: `__fastcall` (the STLport
// algorithm TUs are /Gr: `last` in ecx, the 8-byte value and the 4-byte empty comparator on the stack). Catalog name
// "SortedArray_InsertElement_Uint" (descriptive); called only by the matching __linear_insert @ 0x009B46B0.
// Element: an 8-byte CVectorMap entry pair<unsigned long, 4-byte value> (the CDefinitionManager module's
// CVectorMap<unsigned long, unsigned long> instantiations sort through here); CKeyPairCompareLess compares the keys only, unsigned.
// Shape: STLport 4.6 verbatim: `next = last; --next; while (comp(val, *next)) { *last = *next; last = next; --next; }
// *last = val;` -- the key is held in edx, the next key is pre-loaded at the bottom of the loop.
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_MINION_HEAP_ORIGINAL_ABI_PASS31
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#define FABLE_RETAIL_STLP_POP_HEAP_AUX_PASS22
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#define FABLE_RETAIL_MINION_SORT_POINTER_TRAITS_PASS31
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_CVECTORMAP_SORT
#include <new>
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
template void __fastcall std::__unguarded_linear_insert<std::pair<unsigned long, unsigned long>*, std::pair<unsigned long, unsigned long>, CKeyPairCompareLess<unsigned long, unsigned long> >(std::pair<unsigned long, unsigned long>*, std::pair<unsigned long, unsigned long>, CKeyPairCompareLess<unsigned long, unsigned long>);

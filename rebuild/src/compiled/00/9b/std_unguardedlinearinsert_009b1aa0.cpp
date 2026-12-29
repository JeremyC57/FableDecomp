// void __fastcall std::__unguarded_linear_insert<struct std::pair<unsigned long, long> *, struct std::pair<unsigned long, long>, class CKeyPairCompareLess<unsigned long, long>>(struct std::pair<unsigned long, long> *, struct std::pair<unsigned long, long>, class CKeyPairCompareLess<unsigned long, long>)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B1AA0.
// std::__unguarded_linear_insert(Iter last, T value, Compare comp) -- Insert into a sorted run whose minimum is a sentinel.
// Leaf: ??$__unguarded_linear_insert@PAU?$pair@KJ@std@@U12@V?$CKeyPairCompareLess@KJ@@@std@@YIXPAU?$pair@KJ@0@U10@V?$CKeyPairCompareLess@KJ@@@Z
// Identity: own linear-insert caller 0x009B5920 and its sorting chain establish the element and comparator.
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
template void __fastcall std::__unguarded_linear_insert<std::pair<unsigned long, long>*, std::pair<unsigned long, long>, CKeyPairCompareLess<unsigned long, long> >(std::pair<unsigned long, long>*, std::pair<unsigned long, long>, CKeyPairCompareLess<unsigned long, long>);

// std::__pop_heap(pair<long, long>* first, last, result, pair<long, long> value, CKeyPairCompareLess<long, long>, int*) -- STLport 4.6 _heap.c:
//   *result = *first, then sift value down from the root (__adjust_heap(first, 0, last - first, value, comp))
// Leaf: ??$__pop_heap@PAU?$pair@JJ@std@@U12@V?$CKeyPairCompareLess@JJ@@H@std@@YIXPAU?$pair@JJ@0@00U10@V?$CKeyPairCompareLess@JJ@@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F8D82, 53 bytes, /Gr __fastcall (first ecx, last edx; result, the 8-byte value, the comparator and the
//   distance-type pointer on the stack), `ret 14h`; calls __adjust_heap 0x005F86AA (landed under its exact STLport spelling).
// Identity (LF21; was the made-up ?__pop_heap@@YIXPAUSKeyedLong@@00U1@UCKeyPairCompareLess@@PAJ@Z, shared with its twin 0x005F8D4D): the STLport
//   4.6 template instance (library spelling, as the landed __adjust_heap / __make_heap / make_heap rows of the same hero-ability sort). The two
//   bodies differ only in their __adjust_heap target, so each takes its element type from its callee and its callers: the landed __pop_heap_aux 0x005F8E8F
//   and __partial_sort 0x005F9DA3 of the same pair type bind this exact spelling here (curbind, current sha). Symbol map: OPEN.
// Shape: the shared header's __pop_heap body (FABLE_RETAIL_STLP_HEAP: __adjust_heap declared only), explicitly instantiated, size TU.
#define FABLE_RETAIL_STLP_HEAP
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/EHeroAbility.h"
#pragma optimize("s", on)
template void __fastcall std::__pop_heap(std::pair<long,long>*, std::pair<long,long>*, std::pair<long,long>*, std::pair<long,long>, CKeyPairCompareLess<long,long>, int*);

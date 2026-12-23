// std::__partial_sort(CThing** first, CThing** middle, CThing** last, CThing**, CThingCompare_BestForTargeting2 comp) -- STLport partial sort of the targeting candidates: heapify [first, middle), pop every later candidate the best-for-targeting comparator prefers into the heap, then sort the heap
// Leaf: ??$__partial_sort@PAPAVCThing@@PAV1@VCThingCompare_BestForTargeting2@@@std@@YIXPAPAVCThing@@000VCThingCompare_BestForTargeting2@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Also: local GetLengthSquared respelled GetSquaredMagnitude (the header / FableWin.pdb method, same computation).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound) re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) @ 0x007FAA20, 472 bytes, /Gr `__fastcall` (first ecx, middle edx; last, the
//   value-type pointer and the 52-byte comparator by value on the stack, `ret 3Ch`).
// Identity: the CThing* / CThingCompare_BestForTargeting2 instantiation; its caller is the partial_sort front end
//   0x007FAC00 (landed) and its callees the landed make_heap 0x007FA890, __pop_heap 0x007FA680 and sort_heap
//   0x007FA980 of the same pair. The catalog's "std_Sort_IntroHeap_Things" is descriptive.
// Callees: make_heap 0x007FA890, CThingCompare_BestForTargeting2::GetThingCompareMultiplier 0x007F9E70, CThing::
//   GetPos 0x004C73D0, CVectorCompare_BestForTargeting::GetCompareValueForPoint 0x007F9660 (the landed
//   operator() 0x007F9F00 inlined), __pop_heap(first, last, result, val, comp, int*) 0x007FA680, sort_heap 0x007FA980.
// Shape: STLport `make_heap(first, middle, comp); for (i = middle; i < last; ++i) if (comp(*i, *first))
//   __pop_heap(first, middle, i, _Tp(*i), comp, (int*)0); sort_heap(first, middle, comp);` -- the comparator runs
//   inline on the by-value parameter; every by-value comparator copy is memberwise.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCTARGETED
#define FABLE_RETAIL_CTCENEMY_QUERIES
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CVECTORCOMPARE_BESTFORTARGETING_BODIES
#define FABLE_RETAIL_CVECTORCOMPARE_BESTFORTARGETING_LENGTH_HELPER
#define FABLE_RETAIL_CTHINGCOMPARE_BESTFORTARGETING2_BODIES
#define FABLE_RETAIL_TARGETING_THING_POINTER_ORDER
#define FABLE_RETAIL_TARGETING_THING_POINTER_ORDER_BODY
#include <math.h>
#include "fable_compiler.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCompare_BestForTargeting2.h"

namespace std {
template <class _RandomAccessIterator, class _Compare>
void __fastcall make_heap(_RandomAccessIterator __first, _RandomAccessIterator __last, _Compare __comp);   // 0x007FA890
template <class _RandomAccessIterator, class _Tp, class _Compare, class _Distance>
void __fastcall __pop_heap(_RandomAccessIterator __first, _RandomAccessIterator __last, _RandomAccessIterator __result,
                           _Tp __val, _Compare __comp, _Distance*);                                  // 0x007FA680
template <class _RandomAccessIterator, class _Compare>
void __fastcall sort_heap(_RandomAccessIterator __first, _RandomAccessIterator __last, _Compare __comp);   // 0x007FA980

template <class _RandomAccessIter, class _Tp, class _Compare>
void __fastcall __partial_sort(_RandomAccessIter __first, _RandomAccessIter __middle, _RandomAccessIter __last, _Tp*,
                               _Compare __comp)
{
    make_heap(__first, __middle, __comp);
    for (_RandomAccessIter __i = __middle; __i < __last; ++__i)
        if (__comp(*__i, *__first))
            __pop_heap(__first, __middle, __i, _Tp(*__i), __comp, (int*)0);
    sort_heap(__first, __middle, __comp);
}

template void __fastcall __partial_sort(CThing**, CThing**, CThing**, CThing**, CThingCompare_BestForTargeting2);
}

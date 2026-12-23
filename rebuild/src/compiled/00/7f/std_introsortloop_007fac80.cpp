// std::__introsort_loop(CThing** first, CThing** last, CThing**, int depth_limit, CThingCompare_BestForTargeting2 comp) -- STLport introsort recursion of the targeting candidates: partition around the median of three, recurse on the right part, loop on the left; partial_sort fallback when the depth runs out
// Leaf: ??$__introsort_loop@PAPAVCThing@@PAV1@HVCThingCompare_BestForTargeting2@@@std@@YIXPAPAVCThing@@00HVCThingCompare_BestForTargeting2@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Also: local GetLengthSquared respelled GetSquaredMagnitude (the header / FableWin.pdb method, same computation).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound) re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) @ 0x007FAC80, 466 bytes, /Gr `__fastcall` (first ecx, last edx; the value-type
//   pointer, the depth limit and the 52-byte comparator by value on the stack, `ret 3Ch`).
// Identity: the CThing* / CThingCompare_BestForTargeting2 instantiation (callers: the sort front end 0x007FAE60,
//   landed, and itself); the catalog's "std_introsort_Quicksort" is descriptive.
// Callees: __median(a, b, c, comp) 0x007F9F60, __unguarded_partition(first, last, pivot, comp) 0x007F9FF0 (landed),
//   the implicit comparator copy constructor 0x007F9730 (landed), partial_sort 0x007FAC00 (landed), itself.
// Shape: STLport `while (last - first > __stl_threshold) { if (depth_limit == 0) { partial_sort(first, last, last,
//   comp); return; } --depth_limit; cut = __unguarded_partition(first, last, _Tp(__median(*first, *(first + (last -
//   first) / 2), *(last - 1), comp)), comp); __introsort_loop(cut, last, (_Tp*)0, depth_limit, comp); last = cut; }`
//   -- the by-value comparator copies are memberwise (the CompareInXYPlane byte cached in bl) except the partial_sort
//   one, which calls the out-of-line implicit copy constructor.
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
template <class _Tp, class _Compare>
const _Tp& __fastcall __median(const _Tp& __a, const _Tp& __b, const _Tp& __c, _Compare __comp);   // 0x007F9F60
template <class _RandomAccessIter, class _Tp, class _Compare>
_RandomAccessIter __fastcall __unguarded_partition(_RandomAccessIter __first, _RandomAccessIter __last, _Tp __pivot,
                                                   _Compare __comp);                                 // 0x007F9FF0
template <class _RandomAccessIter, class _Compare>
void __fastcall partial_sort(_RandomAccessIter __first, _RandomAccessIter __middle, _RandomAccessIter __last,
                             _Compare __comp);                                                       // 0x007FAC00

template <class _RandomAccessIter, class _Tp, class _Size, class _Compare>
void __fastcall __introsort_loop(_RandomAccessIter __first, _RandomAccessIter __last, _Tp*, _Size __depth_limit,
                                 _Compare __comp)
{
    _RandomAccessIter __cut;
    while (__last - __first > 16) {
        if (__depth_limit == 0) {
            partial_sort(__first, __last, __last, __comp);
            return;
        }
        --__depth_limit;
        __cut = __unguarded_partition(__first, __last,
                                      _Tp(__median(*__first, *(__first + (__last - __first) / 2), *(__last - 1), __comp)),
                                      __comp);
        __introsort_loop(__cut, __last, (_Tp*)0, __depth_limit, __comp);
        __last = __cut;
    }
}

template void __fastcall __introsort_loop(CThing**, CThing**, CThing**, int, CThingCompare_BestForTargeting2);
}

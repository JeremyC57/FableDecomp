// std::__partial_sort(pair<C3DVector,long>* first, pair<C3DVector,long>* middle, pair<C3DVector,long>* last, pair<C3DVector,long>*, CCompareTargetedPositionsForFirstPersonTargeting comp) -- STLport partial sort of the first-person targeting positions: heapify [first, middle), pop every later position the comparator prefers into the heap, then sort the heap
// Leaf: ??$__partial_sort@PAU?$pair@VC3DVector@@J@std@@U12@VCCompareTargetedPositionsForFirstPersonTargeting@?A0x470a47cf@@@std@@YIXPAU?$pair@VC3DVector@@J@0@000VCCompareTargetedPositionsForFirstPersonTargeting@?A0x470a47cf@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Also: local GetLengthSquared respelled GetSquaredMagnitude (the header / FableWin.pdb method, same computation).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0080AC10, 374 bytes, /Gr `__fastcall` (first ecx, middle edx; last, the
//   value-type pointer and the 0x2c-byte comparator by value on the stack, `ret 34h`).
// Identity: the landed partial_sort front end 0x0080B1A0 names this address as its __partial_sort; the catalog's
//   "std_sort_ContextItems" is wrong (no context items: pair<C3DVector, long> targeted positions).
// Callees: make_heap(first, last, comp) 0x008097D0, CVectorCompare_BestForTargeting::GetCompareValueForPoint 0x007F9660
//   (the inline comparator; its body and GetCompareValue 0x007F9480's are in the TU), __pop_heap(first, last, result, val, comp, int*) 0x00808BD0, sort_heap(first, last, comp)
//   0x0080A3F0 (all __fastcall, out of line).
// Shape: STLport `make_heap(first, middle, comp); for (i = middle; i < last; ++i) if (comp(*i, *first))
//   __pop_heap(first, middle, i, _Tp(*i), comp, (int*)0); sort_heap(first, middle, comp);` -- the comparator inline
//   (`aValue > bValue` over two GetCompareValueForPoint calls, the first result spilled to the `push ecx` word), every
//   by-value comparator copied memberwise (CompareInXYPlane cached in bl), the pair temporary built in its slot.
// B_SH_FPTARGETSORT (2026-12-22): the comparator is a class, not a struct, as in Ego_r.pdb and FableWin.pdb (letter V). Bytes unchanged.
// The comparator's two scorers come from the shared header (inline bodies kept out of line; both only read, so VC7.1 knows that the
// inline comparator leaves the by-value comparator alone and caches its CompareInXYPlane byte in bl across the loop as retail does).
#define FABLE_RETAIL_CVECTORCOMPARE_BESTFORTARGETING_BODIES
#define FABLE_RETAIL_CVECTORCOMPARE_BESTFORTARGETING_LENGTH_HELPER
#include <math.h>
#include "engine/C3DVector.h"
#include "engine/CVectorCompare_BestForTargeting.h"

namespace std {
template <class _T1, class _T2> struct pair {
    _T1 first;
    _T2 second;
    pair(const pair& __o) : first(__o.first), second(__o.second) { }   // STLport's explicit copy constructor
};
}

namespace {
class CCompareTargetedPositionsForFirstPersonTargeting { public:  // Ego_r.pdb, 0x2c bytes
    CVectorCompare_BestForTargeting VectorCompare;         // +0x00
    bool operator()(const std::pair<C3DVector, long>& a, const std::pair<C3DVector, long>& b) const
    {
        const float aValue = VectorCompare.GetCompareValueForPoint(a.first);
        const float bValue = VectorCompare.GetCompareValueForPoint(b.first);
        return aValue > bValue;
    }
};
}
typedef std::pair<C3DVector, long> TargetedPosition;

namespace std {
template <class _RandomAccessIterator, class _Compare>
void __fastcall make_heap(_RandomAccessIterator __first, _RandomAccessIterator __last, _Compare __comp);   // 0x008097D0
template <class _RandomAccessIterator, class _Tp, class _Compare, class _Distance>
void __fastcall __pop_heap(_RandomAccessIterator __first, _RandomAccessIterator __last, _RandomAccessIterator __result,
                           _Tp __val, _Compare __comp, _Distance*);                                  // 0x00808BD0
template <class _RandomAccessIterator, class _Compare>
void __fastcall sort_heap(_RandomAccessIterator __first, _RandomAccessIterator __last, _Compare __comp);   // 0x0080A3F0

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

template void __fastcall __partial_sort(TargetedPosition*, TargetedPosition*, TargetedPosition*, TargetedPosition*,
                                        CCompareTargetedPositionsForFirstPersonTargeting);
}

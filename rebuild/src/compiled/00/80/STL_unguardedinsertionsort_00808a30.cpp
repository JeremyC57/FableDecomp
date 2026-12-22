// std::__unguarded_insertion_sort(PairVectorLong* first, PairVectorLong* last, CCompareTargetedPositionsForFirstPersonTargeting comp) -- SGI/STLport front end: forwards the range and the 0x2C-byte comparator to __unguarded_insertion_sort_aux(first, last, (T*)0, comp)
// Leaf: ??$__unguarded_insertion_sort@PAU?$pair@VC3DVector@@J@std@@VCCompareTargetedPositionsForFirstPersonTargeting@?A0x73f02787@@@std@@YIXPAU?$pair@VC3DVector@@J@0@0VCCompareTargetedPositionsForFirstPersonTargeting@?A0x73f02787@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00808A30, 97 bytes, `ret 2Ch` (__fastcall: first in ecx, last in edx --
// passed through untouched --, the 0x2C-byte comparator by value on the stack; the SGI/STLport algorithm TUs are /Gr).
// Callee: 0x00808120 __unguarded_insertion_sort_aux(first, last, T*, comp) (manifest "_Copy_impl<CNavigationPosition*>"
// is propagated; its loop calls the landed __unguarded_linear_insert 0x008074A0 per element). Caller: 0x00809F02.
// Label: catalogued as `_Insertion_sort<pair<C3DVector,long>*, CCompareTargetedPositionsForFirstPersonTargeting>`; the
// body is SGI's `__unguarded_insertion_sort(first, last, comp) { __unguarded_insertion_sort_aux(first, last,
// __VALUE_TYPE(first), comp); }` emitted out of line.
// Types (Ego_r.pdb): the comparator is one CVectorCompare_BestForTargeting (0x2C), the element std::pair<C3DVector,long>
// -- the models of the landed TU neighbour 0x008074A0 and of 0x00809590.
// Shape: arguments right to left: the comparator's implicit memberwise copy is built in the argument area (`sub esp,2Ch
// ; mov eax,esp`, ten dword moves and the bool byte), then the null value-type pointer is pushed (`push 0`).
// B_SH_FPTARGETSORT (2026-12-22): the row-local pair and comparator are std::pair<C3DVector, long> and the class of the anonymous namespace, and the function is an explicit instantiation of the STLport template. Bytes unchanged.
#include "engine/C3DVector.h"

namespace std {
template <class _T1, class _T2> struct pair {          // 16 bytes for <C3DVector, long>
    _T1 first;                                         // +0x00
    _T2 second;                                        // +0x0C
    pair(const pair& __o) : first(__o.first), second(__o.second) { }   // STLport's explicit copy constructor
};
}

class CVectorCompare_BestForTargeting { public:               // Ego_r.pdb, 0x2C bytes (implicit memberwise copy)
    C3DVector AnchorPos;                               // +0x00
    C3DVector PreferredLine;                           // +0x0C
    float     AngleCompare;                            // +0x18
    float     SqrDistCompare;                          // +0x1C
    float     OverrideShortDistanceFactor;             // +0x20
    float     OverrideShortDistanceFalloff;            // +0x24
    bool      CompareInXYPlane;                        // +0x28
};

namespace {
class CCompareTargetedPositionsForFirstPersonTargeting { public:   // 0x2C bytes; class key V in Ego_r.pdb and FableWin.pdb
    CVectorCompare_BestForTargeting VectorCompare;     // +0x00
};
}

namespace std {
template <class _RandomAccessIter, class _Tp, class _Compare>
void __fastcall __unguarded_insertion_sort_aux(_RandomAccessIter first, _RandomAccessIter last, _Tp* valueType, _Compare comp);   // 0x00808120

template <class _RandomAccessIter, class _Compare>
void __fastcall __unguarded_insertion_sort(_RandomAccessIter first, _RandomAccessIter last, _Compare comp)
{
    __unguarded_insertion_sort_aux(first, last, (pair<C3DVector, long>*)0, comp);
}
template void __fastcall __unguarded_insertion_sort(pair<C3DVector, long>*, pair<C3DVector, long>*, CCompareTargetedPositionsForFirstPersonTargeting);
}

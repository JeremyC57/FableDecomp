// _global::__pop_heap_aux(PairVectorLong* first, PairVectorLong* last, PairVectorLong*, CCompareTargetedPositionsForFirstPersonTargeting comp) -- SGI pop_heap front end for the first-person targeting position heap: move the back element out and sift
// Leaf: ??$__pop_heap_aux@PAU?$pair@VC3DVector@@J@std@@U12@VCCompareTargetedPositionsForFirstPersonTargeting@?A0x2c2d7e99@@@std@@YIXPAU?$pair@VC3DVector@@J@0@00VCCompareTargetedPositionsForFirstPersonTargeting@?A0x2c2d7e99@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00808DB0, length 129 bytes (+ int3 padding), `ret 30h` (the unused T* and the
//   0x2c-byte comparator on the stack; first/last in ecx/edx -- the SGI algorithm TUs are /Gr).
// Label correction: the manifest's `_Pop_heap_0<pair<unsigned long,CSoundPair>*,...>` is propagated; the callee is the
//   pair<C3DVector,long> / CCompareTargetedPositionsForFirstPersonTargeting __pop_heap 0x00808BD0 (`ret 44h`), so this is
//     __pop_heap_aux(first, last, T*, comp) { __pop_heap(first, last - 1, last - 1, T(*(last - 1)), comp, __DISTANCE_TYPE(first)); }
//   of that instantiation (16-byte element: `add edx,-10h`).
// Callee: __pop_heap @ 0x00808BD0.
// Shape: arguments right to left: the null distance pointer (`push 0`), the comparator copied member by member into the
//   argument area (trailing bool through cl), the element copy built in place from *(last - 1) by STLport's explicit pair copy
//   constructor, then result = last - 1 pushed and also passed in edx, first in ecx.
// B_SH_FPTARGETSORT (2026-12-22): the row-local pair and comparator are std::pair<C3DVector, long> and the class of the anonymous namespace, and the function is an explicit instantiation of the STLport template. Bytes unchanged.
#define FABLE_RETAIL_CVECTORCOMPARE_BESTFORTARGETING
#define FABLE_RETAIL_CVECTORCOMPARE_BESTFORTARGETING_BODIES
#include "stlport/fable_containers.h"
#include "engine/CVectorCompare_BestForTargeting.h"
namespace {
class CCompareTargetedPositionsForFirstPersonTargeting {
public:
    CVectorCompare_BestForTargeting VectorCompare;         // +0x00, 0x2C bytes
    bool operator()(const std::pair<C3DVector, long>& a, const std::pair<C3DVector, long>& b) const
    {
        return VectorCompare.GetCompareValueForPoint(a.first) > VectorCompare.GetCompareValueForPoint(b.first);
    }
};
}
typedef std::pair<C3DVector, long> TElem;
typedef CCompareTargetedPositionsForFirstPersonTargeting TLess;
namespace std {
template <class _RandomAccessIterator, class _Tp, class _Compare, class _Distance>
void __fastcall __pop_heap(_RandomAccessIterator __first, _RandomAccessIterator __last, _RandomAccessIterator __result, _Tp __val,
                           _Compare __comp, _Distance*);   // 0x00808BD0
template <class _RandomAccessIterator, class _Tp, class _Compare>
void __fastcall __pop_heap_aux(_RandomAccessIterator __first, _RandomAccessIterator __last, _Tp*, _Compare __comp)
{
    __pop_heap(__first, __last - 1, __last - 1, _Tp(*(__last - 1)), __comp, (int*)0);
}
template void __fastcall __pop_heap_aux(TElem*, TElem*, TElem*, TLess);
}

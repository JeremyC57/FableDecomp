// std::sort_heap(SVectorLongPair* first, SVectorLongPair* last, CCompareTargetedPositionsForFirstPersonTargeting comp) -- heap sort of (C3DVector, long) first-person target positions under the 44-byte position comparator: pop the root to the back until one element remains
// Leaf: ??$sort_heap@PAU?$pair@VC3DVector@@J@std@@VCCompareTargetedPositionsForFirstPersonTargeting@?A0x8be9afa8@@@std@@YIXPAU?$pair@VC3DVector@@J@0@0VCCompareTargetedPositionsForFirstPersonTargeting@?A0x8be9afa8@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0080A3F0, length 143 bytes (+ int3 padding), `ret 2Ch`.
// Identity: the catalog label `_Sort_heap<pair<long,CDefPointer<CContextSensitiveItemDef const>>*,
// CContextSensitivePriorityCompare>` is propagated over the byte-identical skeleton. The stride is 16 (`and -16 ;
// cmp 16`) and the callee 0x00808DB0 (manifest `_Pop_heap_0<pair<unsigned long,CSoundPair>*,...>`, also
// propagated) copies the 44-byte comparator, then `*(last - 1)` (four dwords), and calls the manifest's
// `_Pop_heap<pair<C3DVector,long>*,int,pair<C3DVector,long>,(anon)::CCompareTargetedPositionsForFirstPersonTargeting>`
// @ 0x00808BD0 (`ret 30h`: the value-type pointer + the comparator). Ego_r.pdb:
// CCompareTargetedPositionsForFirstPersonTargeting (44 bytes) = CVectorCompare_BestForTargeting VectorCompare.
// Callees: __pop_heap_aux @ 0x00808DB0 (out of line, __fastcall: first/last in ecx/edx).
// Shape: the 0x007FA980 shape -- `while (last - first > 1) pop_heap(first, last--, comp)` with pop_heap inline;
// the comparator copy is member by member (ten dwords, the CompareInXYPlane byte from a bl hoisted out of the
// loop) because C3DVector has a user copy constructor; then `push 0` for the value-type pointer.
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
template <class _RandomAccessIterator, class _Tp, class _Compare>
void __fastcall __pop_heap_aux(_RandomAccessIterator __first, _RandomAccessIterator __last, _Tp*, _Compare __comp);   // 0x00808DB0
template <class _RandomAccessIterator, class _Compare>
inline void pop_heap(_RandomAccessIterator __first, _RandomAccessIterator __last, _Compare __comp)
{
    __pop_heap_aux(__first, __last, (TElem*)0, __comp);
}
template <class _RandomAccessIterator, class _Compare>
void __fastcall sort_heap(_RandomAccessIterator __first, _RandomAccessIterator __last, _Compare __comp)
{
    while (__last - __first > 1)
        pop_heap(__first, __last--, __comp);
}
template void __fastcall sort_heap(TElem*, TElem*, TLess);
}

// _global::UnguardedLinearInsert_PairVectorLong_008074a0(pair<C3DVector,long>*, pair<C3DVector,long>, CCompareTargetedPositionsForFirstPersonTargeting) -- SGI __unguarded_linear_insert for the first-person targeting position sort
// Leaf: ??$__unguarded_linear_insert@PAU?$pair@VC3DVector@@J@std@@U12@VCCompareTargetedPositionsForFirstPersonTargeting@?A0x02fab400@@@std@@YIXPAU?$pair@VC3DVector@@J@0@U10@VCCompareTargetedPositionsForFirstPersonTargeting@?A0x02fab400@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008074A0, length 119 bytes (+ int3 padding).
// Identity: the manifest's `_Copy_backward<CWaterSeaGenerator::CVertexDef*>` label is propagated and wrong -- the body
// is the SGI `__unguarded_linear_insert(last, T val, Compare comp)` (`ret 3Ch` = the 16-byte value + the 0x2C-byte
// comparator by value). Its TU neighbours are the std::pair<C3DVector,long> heap/sort helpers instantiated with the
// anonymous-namespace CCompareTargetedPositionsForFirstPersonTargeting (0x00807620 _Push_heap, 0x008082C0
// _Adjust_heap, 0x00808A30 _Insertion_sort, 0x00808BD0 _Pop_heap), and the two callers (0x0080819A, 0x00808B7A) are
// the matching insertion-sort loops. The comparator wraps a CVectorCompare_BestForTargeting (0x2C bytes; landed
// GetCompareValueForPoint @ 0x007F9660) and orders by the compare value of the pair's position, larger first.
// Shape: /Gr TU (__fastcall, last in ecx). comp(val, *next) evaluates val's value first and parks it in the frame word
// (`fstp [esp+8]`), then `fcomp ; fnstsw ; test ah,5 ; jp` is `a > b`. The pair's implicit operator= copies four
// dwords through a pointer register (`mov ecx,esi`); the final `*last = val` reloads the value from its argument slot.
// Callees: CVectorCompare_BestForTargeting::GetCompareValueForPoint(const C3DVector&) @ 0x007F9660 (x2 per step).
// B_SH_FPTARGETSORT (2026-12-22): the row-local pair and comparator are std::pair<C3DVector, long> and the class of the anonymous namespace, and the function is an explicit instantiation of the STLport template. Bytes unchanged.
#define FABLE_RETAIL_CVECTORCOMPARE_BESTFORTARGETING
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
template <class _RandomAccessIter, class _Tp, class _Compare>
void __fastcall __unguarded_linear_insert(_RandomAccessIter __last, _Tp __val, _Compare __comp)
{
    _RandomAccessIter __next = __last;
    --__next;
    while (__comp(__val, *__next)) {
        *__last = *__next;
        __last = __next;
        --__next;
    }
    *__last = __val;
}
template void __fastcall __unguarded_linear_insert(TElem*, TElem, TLess);
}

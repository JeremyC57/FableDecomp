// std::pop_heap(PairVectorLong* first, PairVectorLong* last, CCompareTargetedPositionsForFirstPersonTargeting comp) -- SGI/STLport front end: forwards the range and the 0x2C-byte comparator to __pop_heap_aux(first, last, (T*)0, comp)
// Leaf: ??$pop_heap@PAU?$pair@VC3DVector@@J@std@@VCCompareTargetedPositionsForFirstPersonTargeting@?A0xd24fd367@@@std@@YIXPAU?$pair@VC3DVector@@J@0@0VCCompareTargetedPositionsForFirstPersonTargeting@?A0xd24fd367@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00809840, 97 bytes, `ret 2Ch` (__fastcall: first in ecx, last in edx --
// passed through untouched --, the 0x2C-byte comparator by value on the stack; the SGI/STLport algorithm TUs are /Gr).
// Callee: 0x00808DB0 __pop_heap_aux(first, last, T*, comp) (`ret 30h`; manifest "_Pop_heap_0<pair<unsigned long,
// CSoundPair>*>" is propagated; it builds T(*(last - 1)) and calls __pop_heap 0x00808BD0). No direct caller is
// recorded for this body (an out-of-line COMDAT; the twin 0x00808A30 is the __unguarded_insertion_sort front end).
// Label: catalogued as `_Insertion_sort<pair<C3DVector,long>*, CCompareTargetedPositionsForFirstPersonTargeting>`
// (propagated over the byte-identical 0x00808A30); the body is SGI's `pop_heap(first, last, comp) {
// __pop_heap_aux(first, last, __VALUE_TYPE(first), comp); }` emitted out of line.
// Types (Ego_r.pdb): the comparator is one CVectorCompare_BestForTargeting (0x2C), the element std::pair<C3DVector,long>
// -- the models of the landed TU neighbour 0x008074A0 and of 0x00809590.
// Shape: arguments right to left: the comparator's implicit memberwise copy is built in the argument area (`sub esp,2Ch
// ; mov eax,esp`, ten dword moves and the bool byte), then the null value-type pointer is pushed (`push 0`).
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
void __fastcall pop_heap(_RandomAccessIterator __first, _RandomAccessIterator __last, _Compare __comp)
{
    __pop_heap_aux(__first, __last, (TElem*)0, __comp);
}
template void __fastcall pop_heap(TElem*, TElem*, TLess);
}

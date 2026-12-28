// std::__adjust_heap(CThing** first, int holeIndex, int len, CThing* val, CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp) -- sift a hole down to a leaf, then push_heap the value back up
// Leaf: ??$__adjust_heap@
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0097AF70, 142 bytes, __fastcall (/Gr algorithm TU: first in ecx, holeIndex in edx,
//   len, val and the 16-byte comparator on the stack), `ret 18h`.
// Instantiation: the take-cover candidate sort std::sort<CThing**, CThingCompare_InDirectionOfAndNearestToHeuristicBitch>
//   (CAIStateGroup_CreatureTakeCover::ProcessCoverThingList 0x0097AAE0 -> sort 0x0097B660 -> partial_sort/make_heap ->
//   this). Caller evidence: landed __make_heap 0x0097B0E0 and __sort_heap 0x0097B2C0 call 0x0097AF70.
// Callees: CThingCompare_InDirectionOfAndNearestToHeuristicBitch::operator() @ 0x0097ABF0, __push_heap @ 0x0097ADF0.
// Shape: STLport 4.6 `__adjust_heap` (_heap.c). The comparator is copied by value into __push_heap's argument area;
//   retail loads its words two ahead of the stores (`mov ecx,[c+0] ; mov edx,[c+4] ; sub esp,10h ; mov eax,esp ...`).
//   That pipelined copy needs (1) C2DVector with the engine's memberwise user copy constructor and (2) operator()
//   in sight in this TU (text of its home row), so VC7.1 sees the call neither writes nor
//   leaks the comparator. Declaration-only operator() gave `fld/fstp` and late word loads (the parked residue).
// Label: catalog "_Adjust_heap<...>" is the Dinkumware spelling; retail links STLport 4.6 (std::__adjust_heap).
// Build: lane defaults (/O2 /Oy /W3); no inline control (VC7.1 calls operator() by itself).
#include "rebuild_abi.h"
extern "C" double FABLE_CDECL pow(double, double);                                    // _CIpow 0x00BFEB40
extern "C" double FABLE_CDECL sqrt(double);
#ifdef _MSC_VER
#pragma intrinsic(pow, sqrt)
#endif
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_C2DVECTOR_NORMALISE
#include "engine/C2DVector.h"
#include "engine/CThing.h"
// Ego_r.pdb: the 16-byte comparator in the anonymous namespace of CAIStateGroup_CreatureTakeCover.cpp (?A0xeaff0e08): Pos +0x00 the searcher's
// XY position, Dir +0x08 the unit XY direction it wants to move in. Its weight is the direction cosine raised to an odd power that grows with
// the distance, so far things must lie much closer to Dir to rank first. C2DVector's memberwise user copy constructor makes VC7.1 build the
// by-value comparator dword by dword in each callee's argument area.
#include "engine/CThingCompare_InDirectionOfAndNearestToHeuristicBitch.h"

// operator() with the text of its home row 0x0097ABF0. VC7.1 sees that the call neither writes nor keeps the comparator, which
// gives retail's pipelined comparator copies.
bool CThingCompare_InDirectionOfAndNearestToHeuristicBitch::operator()(const CThing* a, const CThing* b) const
{
    C2DVector offsetA = C2DVector(a->GetPos()) - Pos;
    float distanceA = offsetA.GetMagnitude();
    offsetA *= 1.0f / distanceA;
    float dotA = offsetA.Dot(Dir);
    float weightA = GetWeightFromParams(dotA, distanceA);
    C2DVector offsetB = C2DVector(b->GetPos()) - Pos;
    float distanceB = offsetB.GetMagnitude();
    offsetB *= 1.0f / distanceB;
    float dotB = offsetB.Dot(Dir);
    if (GetWeightFromParams(dotB, distanceB) < weightA)
        return true;
    return false;
}
typedef CThingCompare_InDirectionOfAndNearestToHeuristicBitch TComp;

namespace std {
template <class _RandomAccessIterator, class _Distance, class _Tp, class _Compare>
void __fastcall __push_heap(_RandomAccessIterator __first, _Distance __holeIndex, _Distance __topIndex, _Tp __val,
                            _Compare __comp);   // 0x0097ADF0

template <class _RandomAccessIterator, class _Distance, class _Tp, class _Compare>
void __fastcall __adjust_heap(_RandomAccessIterator __first, _Distance __holeIndex, _Distance __len, _Tp __val,
                              _Compare __comp)
{
    _Distance __topIndex = __holeIndex;
    _Distance __secondChild = 2 * __holeIndex + 2;
    while (__secondChild < __len) {
        if (__comp(*(__first + __secondChild), *(__first + (__secondChild - 1))))
            __secondChild--;
        *(__first + __holeIndex) = *(__first + __secondChild);
        __holeIndex = __secondChild;
        __secondChild = 2 * (__secondChild + 1);
    }
    if (__secondChild == __len) {
        *(__first + __holeIndex) = *(__first + (__secondChild - 1));
        __holeIndex = __secondChild - 1;
    }
    __push_heap(__first, __holeIndex, __topIndex, __val, __comp);
}
template void __fastcall __adjust_heap<CThing**, int, CThing*, TComp>(CThing**, int, int, CThing*, TComp);
} // namespace std
// std::__adjust_heap(CThing** first, int holeIndex, int len, CThing* val, CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp) -- sift a hole down to a leaf, then push_heap the value back up
// Leaf: ??$__adjust_heap@PAPAVCThing@@
// Retail: Fable.exe (TLC, VC7.1) @ 0x00978B90, 142 bytes, __fastcall (first in ecx, holeIndex in edx,
//   len, val and the 16-byte comparator on the stack), `ret 18h`.
// PDB: Ego_r 0x0099FF00 and FableWin 0x02C176F0 both spell the Dinkumware
//   ??$_Adjust_heap@PAPAVCThing@@HPAV1@VCThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0xffab493a@@@std@@YIX...
//   The bytes are the STLport 4.6 __adjust_heap body, same as the landed twin 0x0097AF70.
// Callees: comparator operator() 0x00978790, __push_heap 0x00978A00.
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
// Ego_r.pdb: the 16-byte comparator in the anonymous namespace of CAIStateGroup_CreatureAdvanceInCover.cpp (?A0xffab493a): Pos +0x00 the searcher's
// XY position, Dir +0x08 the unit XY direction it wants to move in. Its weight is the direction cosine raised to an odd power that grows with
// the distance, so far things must lie much closer to Dir to rank first. C2DVector's memberwise user copy constructor makes VC7.1 build the
// by-value comparator dword by dword in each callee's argument area.
#include "engine/CThingCompare_InDirectionOfAndNearestToHeuristicBitch.h"

// operator() with the text of its home row 0x00978790. VC7.1 sees that the call neither writes nor keeps the comparator, which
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
                            _Compare __comp);   // 0x00978A00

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
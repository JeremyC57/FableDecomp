// std::__push_heap(CThing** first, int holeIndex, int topIndex, CThing* val, (anonymous namespace)::CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp) -- STLport heap sift-up: while the hole is below the top and comp(parent, val) holds, move the parent down; then store val in the hole
// Leaf: ??$__push_heap@
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00978A00, 97 bytes, /Gr __fastcall (first ecx, holeIndex edx; topIndex, val and the
//   comparator on the stack), `ret 18h`.
// Identity (proven): only caller std::__adjust_heap 0x00978B90 of the advance-in-cover sort std::sort<CThing**, CThingCompare_InDirectionOfAndNearestToHeuristicBitch> (landed siblings 0x00978A80 __unguarded_partition / 0x00978C50 __linear_insert / 0x00978D00 __make_heap); comparator 0x00978790, the 16-byte anonymous-namespace functor of CAIStateGroup_CreatureAdvanceInCover.cpp (Ego_r.pdb) -> `ret 18h`.
// Shape (family K019, representative 0x00748880): STLport 4.6 _heap.c `parent = (hole - 1) / 2; while (hole > top &&
//   comp(*(first + parent), val)) { *(first + hole) = *(first + parent); hole = parent; parent = (hole - 1) / 2; }
//   *(first + hole) = val;` (SGI `hole > top`, signed divides by 2 through cdq/sub/sar).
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
                            _Compare __comp)
{
    _Distance __parent = (__holeIndex - 1) / 2;
    while (__holeIndex > __topIndex && __comp(*(__first + __parent), __val)) {
        *(__first + __holeIndex) = *(__first + __parent);
        __holeIndex = __parent;
        __parent = (__holeIndex - 1) / 2;
    }
    *(__first + __holeIndex) = __val;
}
template void __fastcall __push_heap<CThing**, int, CThing*, TComp>(CThing**, int, int, CThing*, TComp);
} // namespace std
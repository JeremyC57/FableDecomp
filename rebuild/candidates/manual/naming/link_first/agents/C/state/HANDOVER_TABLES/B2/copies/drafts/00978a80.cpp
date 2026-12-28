// std::__unguarded_partition(CThing** first, CThing** last, CThing* pivot, CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp) -- quicksort partition step of the advance-in-cover candidate sort: walk both ends towards the pivot and swap each out-of-place pair, returning the cut
// Leaf: ??$__unguarded_partition@
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00978A80, 126 bytes (+ int3 padding to 128), __fastcall (/Gr algorithm TU: first
//   in ecx, last in edx, pivot and the comparator on the stack), `ret 14h`.
// Instantiation: the advance-in-cover candidate sort: std::sort<CThing**,
//   CThingCompare_InDirectionOfAndNearestToHeuristicBitch> called from
//   CAIStateGroup_CreatureAdvanceInCover::ProcessCoverThingList (0x00979260 -> sort 0x00979870); the Ego_r.pdb
//   symbols carry the anonymous namespace ?A0xffab493a of CAIStateGroup_CreatureAdvanceInCover.cpp.
// Callees: CThingCompare_InDirectionOfAndNearestToHeuristicBitch::operator() @ 0x00978790.
// Shape: STLport 4.x `__unguarded_partition` with an inline `iter_swap`; the comparator is copied into the argument
//   area for each call. The model has the text of the home row of operator() in sight; with it
//   VC7.1 reproduces retail's comparator-copy scheduling (copies loaded two words ahead) and slot sharing.
// Label: catalog "std_sort_Partition_HeuristicBitch" -> the STLport 4.x std::__unguarded_partition instantiation for
//   CThingCompare_InDirectionOfAndNearestToHeuristicBitch (retail links STLport; the Dinkumware names in Ego_r.pdb
//   are a different build).
// Build: the lane defaults (/O2 /Oy /W3); no inline control (VC7.1 calls operator() by itself).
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
template <class _ForwardIter1, class _ForwardIter2>
inline void iter_swap(_ForwardIter1 __i1, _ForwardIter2 __i2)
{
    CThing* __tmp = *__i1;
    *__i1 = *__i2;
    *__i2 = __tmp;
}

template <class _RandomAccessIter, class _Tp, class _Compare>
_RandomAccessIter __fastcall __unguarded_partition(_RandomAccessIter __first, _RandomAccessIter __last,
                                                   _Tp __pivot, _Compare __comp)
{
    for (;;) {
        while (__comp(*__first, __pivot))
            ++__first;
        --__last;
        while (__comp(__pivot, *__last))
            --__last;
        if (!(__first < __last))
            return __first;
        iter_swap(__first, __last);
        ++__first;
    }
}
template CThing** __fastcall __unguarded_partition<CThing**, CThing*, TComp>(CThing**, CThing**, CThing*, TComp);
} // namespace std
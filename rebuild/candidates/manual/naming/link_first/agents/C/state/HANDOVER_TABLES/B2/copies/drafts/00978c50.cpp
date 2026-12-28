// std::__linear_insert(CThing** first, CThing** last, CThing* val, CThingCompare_InDirectionOfAndNearestToHeuristicBitch comp) -- insertion step of the advance-in-cover candidate sort: an element that sorts before the first is moved to the front with one memmove, any other goes through the unguarded insert
// Leaf: ??$__linear_insert@
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00978C50, 107 bytes, __fastcall (/Gr algorithm TU: first in ecx, last in edx,
//   val and the comparator on the stack), `ret 14h`.
// Instantiation: the advance-in-cover candidate sort: std::sort<CThing**,
//   CThingCompare_InDirectionOfAndNearestToHeuristicBitch> called from
//   CAIStateGroup_CreatureAdvanceInCover::ProcessCoverThingList (0x00979260 -> sort 0x00979870); the Ego_r.pdb
//   symbols carry the anonymous namespace ?A0xffab493a of CAIStateGroup_CreatureAdvanceInCover.cpp.
// Callees: CThingCompare_InDirectionOfAndNearestToHeuristicBitch::operator() @ 0x00978790, memmove (import thunk) @
//   0x00BFEAE6, __unguarded_linear_insert @ 0x009789B0.
// Shape: STLport `if (comp(val, *first)) { copy_backward(first, last, last + 1); *first = val; } else
//   __unguarded_linear_insert(last, val, comp);` -- copy_backward over CThing* is `__copy_trivial_backward` = one
//   memmove behind a `> 0` test. The model has the text of the home row of operator() in sight;
//   with it VC7.1 reproduces retail's comparator-copy scheduling (copies loaded two words ahead) and slot sharing.
// Label: catalog "std_sort_InsertionPoint_HeuristicBitch" -> the STLport 4.x std::__linear_insert instantiation for
//   CThingCompare_InDirectionOfAndNearestToHeuristicBitch (retail links STLport; the Dinkumware names in Ego_r.pdb
//   are a different build).
// Build: the lane defaults (/O2 /Oy /W3); no inline control (VC7.1 calls operator() by itself).
#include "rebuild_abi.h"
extern "C" void* __cdecl memmove(void* dest, const void* src, unsigned int count);   // 0x00BFEAE6 (import thunk)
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

// copy_backward over a trivially assignable pointer range is one memmove (`(_Num > 0) ? memmove : result`).
inline void* __copy_trivial_backward(const void* __first, const void* __last, void* __result)
{
    const int _Num = (const char*)__last - (const char*)__first;
    return (_Num > 0) ? memmove((char*)__result - _Num, __first, _Num) : __result;
}
template <class _Tp>
inline _Tp* __copy_backward_ptrs(_Tp* __first, _Tp* __last, _Tp* __result, const __true_type&)
{
    return (_Tp*)__copy_trivial_backward(__first, __last, __result);
}
template <class _BidirectionalIter1, class _BidirectionalIter2>
inline _BidirectionalIter2 copy_backward(_BidirectionalIter1 __first, _BidirectionalIter1 __last,
                                         _BidirectionalIter2 __result)
{
    return __copy_backward_ptrs(__first, __last, __result, __true_type());
}

template <class _RandomAccessIter, class _Tp, class _Compare>
void __fastcall __unguarded_linear_insert(_RandomAccessIter __last, _Tp __val, _Compare __comp);   // 0x009789B0

template <class _RandomAccessIter, class _Tp, class _Compare>
void __fastcall __linear_insert(_RandomAccessIter __first, _RandomAccessIter __last, _Tp __val, _Compare __comp)
{
    if (__comp(__val, *__first)) {
        copy_backward(__first, __last, __last + 1);
        *__first = __val;
    }
    else
        __unguarded_linear_insert(__last, __val, __comp);
}
template void __fastcall __linear_insert<CThing**, CThing*, TComp>(CThing**, CThing**, CThing*, TComp);
} // namespace std
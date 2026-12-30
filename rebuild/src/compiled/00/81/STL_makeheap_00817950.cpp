// std::__make_heap(THitLocationIntersectionElement* first, THitLocationIntersectionElement* last, THitLocationIntersectionElementPred comp, THitLocationIntersectionElement*, int*) -- SGI make_heap of the hit-location ray intersections by key: sift every parent down from (len-2)/2 to the root with __adjust_heap, each fed a by-value copy of the parent
// Leaf: ??$__make_heap@PAUTHitLocationIntersectionElement@?A0x47d2f829@@UTHitLocationIntersectionElementPred@2@U12@H@std@@YIXPAUTHitLocationIntersectionElement@?A0x47d2f829@@0UTHitLocationIntersectionElementPred@2@0PAH@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00817950, 120 bytes, `ret 0Ch` (__fastcall: first in ecx, last in edx, the
// empty comparator's slot, the value-type pointer and the Distance* on the stack -- the SGI/STLport algorithm TUs are /Gr).
// Callee: std::__adjust_heap(first, holeIndex, len, T value, comp) @ 0x008175D0 (same instantiation; /Gr: first in ecx,
// holeIndex in edx, then len, the 32-byte value and the comparator slot).
// Types (Ego_r.pdb, anonymous namespace 0x5EBD2A70): THitLocationIntersectionElement (32 bytes) = long key +0,
// CHitLocation* hit_location +4, C3DVector intersection_pos +8, C3DVector outward_normal +0x14; the predicate is empty.
// Shape: `if (last - first < 2) return; len = last - first; parent = (len - 2) / 2; for (;;) { __adjust_heap(first,
// parent, len, T(*(first + parent)), comp); if (parent == 0) return; parent--; }` -- the element's implicit copy is
// memberwise (C3DVector has a user copy constructor), built straight into the argument area (`sub esp,20h ; mov eax,esp`)
// from a strength-reduced `first + parent*32 + 10h` pointer. Same element model as the matched 0x00817540 (chunk 356).
// Label: catalogued as Dinkumware `_Make_heap<THitLocationIntersectionElement*, int, ..., THitLocationIntersectionElementPred>`.
namespace NHitLocations { class CHitLocation; }

#include "engine/C3DVector.h"

namespace {
struct THitLocationIntersectionElement {           // 32 bytes (implicit memberwise copy, trivial assignment)
    long          key;                             // +0x00
    NHitLocations::CHitLocation* hit_location;                    // +0x04
    C3DVector     intersection_pos;                // +0x08
    C3DVector     outward_normal;                  // +0x14
};

struct THitLocationIntersectionElementPred {       // empty functor, passed in a 4-byte slot
    bool operator()(const THitLocationIntersectionElement& a, const THitLocationIntersectionElement& b) const { return a.key < b.key; }
};
}

namespace std {
template <class _RandomAccessIter, class _Distance, class _Tp, class _Compare>
void __fastcall __adjust_heap(_RandomAccessIter first, _Distance holeIndex, _Distance len, _Tp value, _Compare comp);   // 0x008175D0

template <class _RandomAccessIter, class _Compare, class _Tp, class _Distance>
void __fastcall __make_heap(_RandomAccessIter first, _RandomAccessIter last, _Compare comp, _Tp*, _Distance*)
{
    if (last - first < 2)
        return;
    _Distance len = last - first;
    _Distance parent = (len - 2) / 2;
    for (;;) {
        __adjust_heap(first, parent, len, _Tp(*(first + parent)), comp);
        if (parent == 0)
            return;
        parent--;
    }
}
template void __fastcall __make_heap(THitLocationIntersectionElement*, THitLocationIntersectionElement*,
                                     THitLocationIntersectionElementPred, THitLocationIntersectionElement*, int*);
}
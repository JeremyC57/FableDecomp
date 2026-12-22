// std::__adjust_heap(CThing** first, int holeIndex, int len, CThing* val, CCompare_FurthestFromInitPos2D comp) -- sift a hole down through the children the predicate orders last, then push the value back up
// Leaf: ??$__adjust_heap@PAPBVCThing@@HPBV1@VCCompare_FurthestFromInitPos2D@?A0xbace7c20@@@std@@YIXPAPBVCThing@@HHPBV1@VCCompare_FurthestFromInitPos2D@?A0xbace7c20@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00748C90, 115 bytes, `ret 0Ch` (link-time __fastcall: first in ecx, holeIndex in
//   edx, then len, the value and the comparator on the stack).
// Callees: CCompare_FurthestFromInitPos2D::operator()(CThing*, CThing*) const @ 0x007483E0 (landed),
//   __push_heap(first, holeIndex, topIndex, val, comp) @ 0x00748880 (__fastcall, `ret 0Ch`; the manifest's
//   `_Push_heap<float*,...>` is a propagation).
// Callers: the thing-pointer heap/partial-sort family (0x00749050 make_heap, 0x00749530 partial_sort, 0x00749390 sort_heap).
// Label: the manifest's `_Adjust_heap<CThingBuilding**,int,CThingBuilding*,CIsHouseLargerThan>` is a propagated
//   Dinkumware spelling; the comparator is the one landed at 0x007483E0 (CCompare_FurthestFromInitPos2D).
// Shape: STLport `__adjust_heap`: topIndex is homed in the `push ecx` word; the predicate runs on the comparator
//   argument slot (`lea ecx,[esp+28h]`) with the two child pointers pushed right to left; `dec esi` picks the left child;
//   the tail passes the value and the comparator dword straight from their argument slots to __push_heap.
// B_SH_FPTARGETSORT (2026-12-22): the predicate is a class of the file's anonymous namespace over const CThing*, as in Ego_r.pdb, and the function is an explicit instantiation of the STLport template. Bytes unchanged.
class CThing;

namespace {
class CCompare_FurthestFromInitPos2D { public:
    bool operator()(const CThing* a, const CThing* b) const;              // 0x007483E0
};
}

namespace std {
template <class RandomAccessIter, class Distance, class T, class Compare>
void __fastcall __push_heap(RandomAccessIter first, Distance holeIndex, Distance topIndex, T val, Compare comp);   // 0x00748880

template <class RandomAccessIter, class Distance, class T, class Compare>
void __fastcall __adjust_heap(RandomAccessIter first, Distance holeIndex, Distance len, T val, Compare comp)
{
    Distance topIndex = holeIndex;
    Distance secondChild = 2 * holeIndex + 2;
    while (secondChild < len) {
        if (comp(*(first + secondChild), *(first + (secondChild - 1))))
            secondChild--;
        *(first + holeIndex) = *(first + secondChild);
        holeIndex = secondChild;
        secondChild = 2 * (secondChild + 1);
    }
    if (secondChild == len) {
        *(first + holeIndex) = *(first + (secondChild - 1));
        holeIndex = secondChild - 1;
    }
    __push_heap(first, holeIndex, topIndex, val, comp);
}

template void __fastcall __adjust_heap(const CThing**, int, int, const CThing*, CCompare_FurthestFromInitPos2D);
}

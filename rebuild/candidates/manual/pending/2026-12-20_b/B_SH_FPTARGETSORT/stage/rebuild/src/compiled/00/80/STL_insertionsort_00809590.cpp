// std::__insertion_sort(PairVectorLong* first, PairVectorLong* last, CCompareTargetedPositionsForFirstPersonTargeting comp) -- STLport insertion sort over the first-person targeting (position, index) pairs with the 0x2C-byte comparator passed by value: every element after the first goes through the out-of-line __linear_insert(first, i, *i, comp)
// Leaf: ??$__insertion_sort@PAU?$pair@VC3DVector@@J@std@@VCCompareTargetedPositionsForFirstPersonTargeting@?A0x3369463d@@@std@@YIXPAU?$pair@VC3DVector@@J@0@0VCCompareTargetedPositionsForFirstPersonTargeting@?A0x3369463d@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00809590, 159 bytes, `ret 2Ch` (__fastcall: first in ecx, last in edx, the
// 0x2C-byte comparator by value on the stack -- the SGI/STLport algorithm TUs are /Gr).
// Callee: 0x00808AA0 __linear_insert(first, last, value, comp) (`ret 3Ch` = the 16-byte value + the comparator).
// Types (Ego_r.pdb): CCompareTargetedPositionsForFirstPersonTargeting (anonymous namespace, 0x2C) = one
// CVectorCompare_BestForTargeting { C3DVector AnchorPos, PreferredLine; float AngleCompare, SqrDistCompare,
// OverrideShortDistanceFactor, OverrideShortDistanceFalloff; bool CompareInXYPlane; }; the element is std::pair<C3DVector,
// long> -- the models of the landed TU neighbour 0x008074A0 and of 0x0080AA60.
// Label: catalogued as `_Insertion_sort1<NGraphicAppearance::CMeshInfo*, CSortPrimaryMeshesFirst>` (propagated).
// Shape: arguments are built right to left, both in the argument area: the comparator first -- its implicit memberwise
// copy (C3DVector has a user copy constructor, so ten direct dword moves re-read from the comparator slot each pass and
// the bool byte, hoisted once into bl; the three pad bytes are not copied) -- then STLport's explicit pair copy of `*i`.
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
template <class _RandomAccessIter, class _Tp, class _Compare>
void __fastcall __linear_insert(_RandomAccessIter __first, _RandomAccessIter __last, _Tp __val, _Compare __comp);   // 0x00808AA0
template <class _RandomAccessIter, class _Compare>
void __fastcall __insertion_sort(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp)
{
    if (__first == __last)
        return;
    for (_RandomAccessIter __i = __first + 1; __i != __last; ++__i)
        __linear_insert(__first, __i, *__i, __comp);
}
template void __fastcall __insertion_sort(TElem*, TElem*, TLess);
}

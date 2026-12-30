// CNavQuadTree::IsActionPoint(const C2DVector&) const (Ego_r.pdb / FableWin.pdb): std::find over ActionPoints (CNavigationPosition, 12 bytes).
// Leaf: ?IsActionPoint@CNavQuadTree@@QBE_NABVC2DVector@@@Z
// Naming (R1, 2026-12-24): the self was ?ContainsPosition@CPositionList_00a77540@@QBE_NABVC3DVector@@@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A77540.
#define FABLE_RETAIL_CNAVQUADTREE_ISACTIONPOINT_ONE
#include "engine/C2DVector.h"
#include "engine/CNavigationPosition.h"
namespace std {
struct random_access_iterator_tag { random_access_iterator_tag() { } };
template <class _RandomAccessIter, class _Tp>
_RandomAccessIter __fastcall __find(_RandomAccessIter __first, _RandomAccessIter __last, const _Tp& __val, const random_access_iterator_tag&);   // 0x00A7EB00
}
#include "engine/CNavQuadTree.h"
bool CNavQuadTree::IsActionPoint(const C2DVector& position) const
{
    const CNavigationPosition* last = ((const CNavigationPosition* const*)ActionPoints)[1];
    return std::__find(((const CNavigationPosition* const*)ActionPoints)[0], last, position, std::random_access_iterator_tag()) != last;
}

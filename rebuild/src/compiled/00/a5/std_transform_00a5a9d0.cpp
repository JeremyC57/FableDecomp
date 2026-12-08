// std::transform<const C3DVector*, std::back_insert_iterator<std::vector<C2DVector> >, (anonymous namespace)::CTransformWorldCoordsToPlaneCoords> -- project every point of [first, last) onto the plane basis ((p - origin).axis_x, (p - origin).axis_y) and append it to the vector behind the back inserter; returns the inserter
// Leaf: ??$transform@PBVC3DVector@@V?$back_insert_iterator@V?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@@std@@VCTransformWorldCoordsToPlaneCoords@?A0xfeefc00d@@@std@@YI?AV?$back_insert_iterator@V?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@@0@PBVC3DVector@@0V10@VCTransformWorldCoordsToPlaneCoords@?A0xfeefc00d@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5A9D0, 203 bytes (+5 int3), __fastcall (`YI`, as the PDBs spell every transform of this
//   functor): hidden result pointer in ecx, `first` in edx, then last, the inserter and the 12-byte functor by value; `ret 14h`.
// Identity: Ego_r.pdb 0x00BB3440 / FableWin.pdb 0x03248EB0 transform<..., back_insert_iterator<vector<C2DVector> >,
//   CTransformWorldCoordsToPlaneCoords@?A0xfeefc00d> (those builds use VS STL iterators; retail's STLport 4.6 passes const C3DVector*).
//   Callers: NBBBMaths::CSphere::GetFirstIntersectionWithTriangle 0x00A58B50 and NBBBMaths::CCylinder::GetFirstIntersectionWithTriangle
//   0x00A593F0 (both landed), as `std::transform(triangle.begin(), triangle.end(), std::back_inserter(points),
//   CTransformWorldCoordsToPlaneCoords(origin, axis_x, axis_y))`. The anonymous-namespace hash is per TU (EXTRA_RULES 2026-11-20):
//   the Leaf line gives the PDB's ?A0xfeefc00d.
// Text: the functor and STLport's transform exactly as the landed TU-mates 0x00A58B50 / 0x00A593F0 define them (functor names from
//   FableWin.pdb ??0CTransformWorldCoordsToPlaneCoords@?A0xfeefc00d@@QAE@ABVC3DVector@@00@Z and Ego_r layout PlaneOrigin / AxisX /
//   AxisY); operator() and push_back expand in the loop. The emitted transform is this row's explicit instantiation.
// Callees: vector<C2DVector>::_M_insert_overflow(pos, x, const __false_type&, n, atend) @ 0x004416E0 (the owner row's spelling).
// Pick-any: the object also emits header copies; none NEQ. Bound or owned ones, all EQ to retail (rel32 masked): operator new(size_t,
//   void*) 0x00405C10 (5), vector<C2DVector>::_M_clear 0x00440E60 (14), _M_insert_overflow 0x004416E0 (259, the one the leaf calls),
//   push_back 0x004428B0 (58), back_insert_iterator::operator= 0x00A5A910 (69), the functor's operator() 0x00A58720 (100; owner spelled
//   ??RCProjectOntoPlane@@ at HEAD, see NAME_FIXES). The C3DVector / C2DVector / iterator inlines have no binding at HEAD.
#include <math.h>
#pragma intrinsic(sqrt,fabs)
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_BACK_INSERTER
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
namespace {
class CTransformWorldCoordsToPlaneCoords {
public:
    CTransformWorldCoordsToPlaneCoords(const C3DVector& plane_origin, const C3DVector& axis_x, const C3DVector& axis_y)
        : PlaneOrigin(&plane_origin), AxisX(&axis_x), AxisY(&axis_y) { }
    C2DVector operator()(const C3DVector& pos) const
    {
        C3DVector offset = pos - *PlaneOrigin;
        return C2DVector(offset.Dot(*AxisX), offset.Dot(*AxisY));
    }
private:
    const C3DVector* PlaneOrigin;
    const C3DVector* AxisX;
    const C3DVector* AxisY;
};
}
namespace std {
template <class _InputIter, class _OutputIter, class _UnaryOperation>
_OutputIter transform(_InputIter __first, _InputIter __last, _OutputIter __result, _UnaryOperation __opr)
{
    for ( ; __first != __last; ++__first, ++__result)
        *__result = __opr(*__first);
    return __result;
}
}
template std::back_insert_iterator<std::vector<C2DVector> > std::transform(const C3DVector*, const C3DVector*,
    std::back_insert_iterator<std::vector<C2DVector> >, CTransformWorldCoordsToPlaneCoords);
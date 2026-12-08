// (anonymous namespace)::CTransformWorldCoordsToPlaneCoords::operator()(const C3DVector& pos) const -- project a 3D point onto a plane basis: the dot products of (pos - origin) with the two in-plane axes, returned as a C2DVector
// Leaf: ??RCTransformWorldCoordsToPlaneCoords@?A0x
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A58720, 100 bytes (+28 int3), `ret 8` (thiscall, the C2DVector result
//   through the hidden pointer, then the point). No callees, no callers by address: the out-of-line COMDAT of the
//   functor whose inline copy runs inside the transform at 0x00A5A9D0 (same three borrowed pointers: origin +0,
//   axis X +4, axis Y +8; built by the callers 0x00A58DBC / 0x00A59781 next to IsPointInsideTriangleInThePlane).
// Identity (NFB13, acctB_b12b17): FableWin.pdb 0x03249D40
//   ??RCTransformWorldCoordsToPlaneCoords@?A0xfeefc00d@@QBE?AVC2DVector@@ABVC3DVector@@@Z (one PDB set for the ??R; Ego_r.pdb has the
//   class layout PlaneOrigin +0 / AxisX +4 / AxisY +8 and the transform instances 0x00BB32B0 / 0x00BB3440 over the same ?A0xfeefc00d
//   class). The anonymous-namespace hash is per TU (EXTRA_RULES 2026-11-20): the Leaf is the prefix form, the PDB's hash is
//   ?A0xfeefc00d. Was the descriptive ??RCProjectOntoPlane@@QBE?AVC2DVector@@ABVC3DVector@@@Z.
// Text: the functor exactly as the landed TU-mates 0x00A58B50 / 0x00A593F0 / 0x00A5A9D0 define it (FableWin.pdb
//   ??0CTransformWorldCoordsToPlaneCoords@?A0xfeefc00d@@QAE@ABVC3DVector@@00@Z), with operator() defined out of line so this row emits it.
// Shape: `C3DVector offset = pos - *PlaneOrigin; return C2DVector(offset.Dot(*AxisX), offset.Dot(*AxisY));` -- the constructor's
//   arguments are evaluated right to left (the AxisY product first), offset.x stays on the x87 stack while offset.y / offset.z are
//   homed in the frame, the two sums are stored through the hidden pointer after an `fxch`.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
namespace {
class CTransformWorldCoordsToPlaneCoords {
public:
    CTransformWorldCoordsToPlaneCoords(const C3DVector& plane_origin, const C3DVector& axis_x, const C3DVector& axis_y)
        : PlaneOrigin(&plane_origin), AxisX(&axis_x), AxisY(&axis_y) { }
    C2DVector operator()(const C3DVector& pos) const;
private:
    const C3DVector* PlaneOrigin;
    const C3DVector* AxisX;
    const C3DVector* AxisY;
};
}

C2DVector CTransformWorldCoordsToPlaneCoords::operator()(const C3DVector& pos) const
{
    C3DVector offset = pos - *PlaneOrigin;
    return C2DVector(offset.Dot(*AxisX), offset.Dot(*AxisY));
}

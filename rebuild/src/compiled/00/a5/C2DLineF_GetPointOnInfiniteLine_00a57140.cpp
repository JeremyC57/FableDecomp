// C2DLineF::GetPointOnInfiniteLine(const C2DVector& point) const -- project a point onto the infinite line through Point1 and Point2
// Leaf: ?GetPointOnInfiniteLine@C2DLineF@@QBE?AVC2DVector@@ABV2@@Z
// Grade: MATCH (fg f1, stock flags): the FableWin statement form (named `vector` and `point2D` locals, Dot over Dot inline in operator*)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A57140, 90 bytes, `ret 8` (hidden C2DVector result, point). Name: Ego_r.pdb / FableWin.pdb.
// FableWin 0x0324CE00 (lib_line.obj, locals `vector` -16 and `point2D` -8): vector = Point2 - Point1; point2D copy-constructed from
//   point; vector.Dot(point2D - Point1) / vector.Dot(vector) passed straight to operator*(float); Point1 + (vector * t) built into
//   the result.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DLINEF_POINT_ON_LINE_PASS24
#include "engine/C2DLineF.h"

C2DVector C2DLineF::GetPointOnInfiniteLine(const C2DVector& point) const
{
    C2DVector vector = Point2 - Point1;
    C2DVector point2D(point);
    return Point1 + vector * (vector.Dot(point2D - Point1) / vector.Dot(vector));
}
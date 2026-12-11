// C2DLineF::GetPointOnInfiniteLine(const C2DVector& point) const -- project a point onto the infinite line through Point1 and Point2
// Leaf: ?GetPointOnInfiniteLine@C2DLineF@@QBE?AVC2DVector@@ABV2@@Z
// Grade: MATCH (fg f1, stock flags): the FableWin statement form (named `vector` and `point2D` locals, Dot over Dot inline in operator*)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A57140, 90 bytes, `ret 8` (hidden C2DVector result, point). Name: Ego_r.pdb / FableWin.pdb.
// FableWin 0x0324CE00 (lib_line.obj, locals `vector` -16 and `point2D` -8): vector = Point2 - Point1; point2D copy-constructed from
//   point; vector.Dot(point2D - Point1) / vector.Dot(vector) passed straight to operator*(float); Point1 + (vector * t) built into
//   the result.
// Option S owner. Ego_r and FableWin place both methods in lib_line.obj.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_DIVASSIGN_PASS26
#define FABLE_RETAIL_C2DVECTOR_MAGNITUDE_GFFASTSQRT_PASS26
#define FABLE_RETAIL_C2DLINEF_POINT_ON_LINE_PASS24
#include "rebuild_abi.h"
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#include "engine/C3DVector.h"
#include "engine/C2DLineF.h"


C2DVector C2DLineF::GetPointOnInfiniteLine(const C2DVector& point) const
{
    C2DVector vector = Point2 - Point1;
    C2DVector point2D(point);
    return Point1 + vector * (vector.Dot(point2D - Point1) / vector.Dot(vector));
}

float C2DLineF::GetPointOnLine(const C2DVector& point,C2DVector& point_on_line,float radius,
                               C2DVector* point_on_infinite_line,bool* off_start) const
{
    C2DVector along_line=Point2-Point1;
    float line_length=along_line.GetMagnitude();
    if (line_length==0.0f) {
        point_on_line=Point1;
        if (point_on_infinite_line)
            *point_on_infinite_line=Point1;
        if (off_start)
            *off_start=false;
        return 0.0f;
    }
    along_line/=line_length;
    C2DVector to_point=point-Point1;
    float dist=along_line.Dot(to_point);
    if (off_start)
        *off_start=dist<0.0f ? true : false;
    float dist_off_line;
    if (line_length<radius*2.0f) {
        point_on_line=(Point1+Point2)*0.5f;
        if (point_on_infinite_line)
            *point_on_infinite_line=GetPointOnInfiniteLine(point);
        return radius-line_length;
    } else if (dist<radius) {
        point_on_line=Point1+along_line*radius;
        dist_off_line=radius-dist;
        if (point_on_infinite_line)
            *point_on_infinite_line=Point1+along_line*dist;
    } else if (dist>line_length-radius) {
        point_on_line=Point2-along_line*radius;
        dist_off_line=dist-(line_length+radius);
        if (point_on_infinite_line)
            *point_on_infinite_line=Point1+along_line*dist;
    } else {
        point_on_line=Point1+along_line*dist;
        dist_off_line=0.0f;
        if (point_on_infinite_line)
            *point_on_infinite_line=point_on_line;
    }
    return dist_off_line;
}

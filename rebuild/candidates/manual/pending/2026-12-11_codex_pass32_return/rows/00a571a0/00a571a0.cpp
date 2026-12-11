// Leaf: ?GetPointOnLine@C2DLineF@@QBEMABVC2DVector@@AAV2@MPAV2@PA_N@Z
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_DIVASSIGN_PASS26
#define FABLE_RETAIL_C2DVECTOR_MAGNITUDE_GFFASTSQRT_PASS26
#define FABLE_RETAIL_C2DLINEF_POINT_ON_LINE_PASS24
#include "rebuild_abi.h"
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#include "engine/C3DVector.h"
#include "engine/C2DLineF.h"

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

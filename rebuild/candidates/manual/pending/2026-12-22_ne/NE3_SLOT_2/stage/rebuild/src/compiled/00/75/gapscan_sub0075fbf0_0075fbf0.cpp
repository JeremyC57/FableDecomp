// CTCCameraPointScriptedSpline::GetCameraPointType() const -- CAMERA_POINT_TYPE_SCRIPTED_SPLINE (7)
// Leaf: ?GetCameraPointType@CTCCameraPointScriptedSpline@@UBE?AW4ECameraPointType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0075FBF0, thiscall.
// Identity: slot 28 of the class's retail RTTI vftable 0x0126A0BC; Ego_r.pdb and FableWin.pdb both list the method, and the class tables of both
//   donors hold it at the matching slot. The body has byte-identical twins elsewhere; the slot separates them.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VTABLE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_POINTTYPES
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_GETCAMERAPOINTTYPE
#include "engine/CTCCameraPointScriptedSpline.h"

ECameraPointType CTCCameraPointScriptedSpline::GetCameraPointType() const
{
    return CAMERA_POINT_TYPE_SCRIPTED_SPLINE;
}

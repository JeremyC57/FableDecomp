// NGraphicAppearance::CTCGraphicAppearance::GetFocalPos(float interpolate) const -- find the focal point or use parent render position.
// Leaf: ?GetFocalPos@CTCGraphicAppearance@NGraphicAppearance@@QBE?AVC3DVector@@M@Z
// Retail: 004c1060,126 bytes,thiscall hidden result.
// GetHelperPoint 0x004C0560 stands in this unit with the body of its own row (Fable.exe: the same file).
#include "../src/compiled/00/4c/NGraphicAppearanceCTCGraphicAppearance_GetHelperPoint_004c0560.cpp"
extern const CCharString MAIN_FOCAL_POSITION_NAME;
extern const CCharString TARGETING_CURSOR_POSITION_NAME;
namespace NGraphicAppearance {
C3DVector CTCGraphicAppearance::GetFocalPos(float interpolate)const {
 C3DVector pos;
 if(GetHelperPoint(MAIN_FOCAL_POSITION_NAME,0,0,pos,interpolate))return pos;
 if(GetHelperPoint(TARGETING_CURSOR_POSITION_NAME,0,0,pos,interpolate))return pos;
 pos=GetRenderPositionForThing(GetParentThing(),interpolate);
 return pos;
}
}

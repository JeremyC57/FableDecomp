// FableWin 0359F44A. Reads the script position and XY bearing in turns.
#define FABLE_RETAIL_C3DVECTOR_INITFROMANGLES_GFSIN
#define FABLE_RETAIL_C3DVECTOR_ANGLE_FORMALS_MAGNITUDE_PASS26
// Leaf: ?GetPositionInFrontOfThing@@YI?AVC3DVector@@ABVCScriptThing@@M@Z
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ANGLE_BODIES
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
C3DVector FABLE_FASTCALL GetPositionInFrontOfThing(const CScriptThing& thing, float dist)
{
    C3DVector dirvec;
    dirvec.InitialiseFromAngles(thing.GetAngleXY(), 0.0f, dist);
    return dirvec + thing.GetPos();
}
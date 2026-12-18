// Leaf: ?GetAngleXY@CGameScriptThing@@UBEMXZ
// CGameScriptThing::GetAngleXY @ 0x008cff10
// Retail: d9 41 40 c3  =>  fld DWORD PTR [ecx+0x40] ; ret
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CGAMESCRIPTTHING
#define FABLE_RETAIL_CGAMESCRIPTTHING_VIRTUALS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CGameScriptThing.h"


float CGameScriptThing::GetAngleXY() const
{
    return AngleXY;
}

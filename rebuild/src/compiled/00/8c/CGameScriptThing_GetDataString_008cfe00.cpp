// CGameScriptThing::GetDataString() const -- a copy of DataString (+0x24)
// Leaf: ?GetDataString@CGameScriptThing@@UBE?AVCCharString@@XZ
// Retail: Fable.exe @ 0x008CFE00, 22 bytes, `ret 4` (hidden return buffer). Slot 3 of the class table 0x012852CC (RTTI .?AVCGameScriptThing@@).
// Name: Ego_r.pdb 0x00906E30 + FableWin.pdb 0x02AFEDD0. Callee: CCharString::CCharString(const CCharString&) @ 0x0099EC30.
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

CCharString CGameScriptThing::GetDataString() const
{
    return DataString;
}

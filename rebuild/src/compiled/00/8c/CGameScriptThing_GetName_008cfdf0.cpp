// CGameScriptThing::GetName() const -- the script thing's Name member (+0x20), returned by reference
// Leaf: ?GetName@CGameScriptThing@@UBEABVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008CFDF0, `lea eax,[ecx+20h] ; ret` (vtable 0x012852CC override of CScriptThing::GetName).
// HP11 (RHP10-2): the placeholder row (struct C_008cfdf0, member function M returning &pad[0x20]) re-authored as the PDB
//   override on engine/CGameScriptThing.h's retail branch with FABLE_RETAIL_CGAMESCRIPTTHING_VIRTUALS (the landed 0x008D0110 IsNull form).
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

const CCharString& CGameScriptThing::GetName() const
{
    return Name;
}

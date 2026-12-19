// NScript::CV_SingingStonesScript::CManWithDoorName::GetParentScript -- returns the owning level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CManWithDoorName@CV_SingingStonesScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ED1780, 4 bytes, thiscall. Slot 3 of the entity vtable 0x012F2C98 (read from retail .rdata).
// Identity: PDB ?GetParentScript@CManWithDoorName@CV_SingingStonesScript@NScript@@UBEPAVCScriptBase@@XZ (the header declares the override); the slot is in LEFT_SMALL (data-referenced only).
//   New manifest row (missing-code round, kit MC3_ENTITY_1); shared header engine/CV_SingingStonesScript.h.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CV_SINGINGSTONESSCRIPT_MANWITHDOORNAME_CTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CV_SingingStonesScript.h"
CScriptBase* NScript::CV_SingingStonesScript::CManWithDoorName::GetParentScript() const
{
    return &ParentClass;
}

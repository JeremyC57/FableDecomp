// NScript::CV_LostTraderScript::CLostTraderBrother::GetParentScript -- returns the owning level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CLostTraderBrother@CV_LostTraderScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EA5090, 4 bytes, thiscall. Slot 3 of the entity vtable 0x012EE034 (read from retail .rdata).
// Identity: PDB ?GetParentScript@CLostTraderBrother@CV_LostTraderScript@NScript@@UBEPAVCScriptBase@@XZ (the header declares the override); the slot is in LEFT_SMALL (data-referenced only).
//   New manifest row (missing-code round, kit MC3_ENTITY_1); shared header engine/CV_LostTraderScript.h.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CV_LOSTTRADERSCRIPT_BROTHER_ENTITY
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CV_LostTraderScript.h"
CScriptBase* NScript::CV_LostTraderScript::CLostTraderBrother::GetParentScript() const
{
    return &ParentClass;
}

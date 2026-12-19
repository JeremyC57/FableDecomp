// NScript::CV_SickChildScript::CTalkingTrader2::GetParentScript -- returns the owning level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CTalkingTrader2@CV_SickChildScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ECCA00, 4 bytes, thiscall. Slot 3 of the entity vtable 0x012F2348 (read from retail .rdata).
// Identity: PDB ?GetParentScript@CTalkingTrader2@CV_SickChildScript@NScript@@UBEPAVCScriptBase@@XZ (the header declares the override); the slot is in LEFT_SMALL (data-referenced only).
//   New manifest row (missing-code round, kit MC3_ENTITY_1); shared header engine/CV_SickChildScript.h.
#define FABLE_RETAIL_NSCRIPT
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CV_SickChildScript.h"
CScriptBase* NScript::CV_SickChildScript::CTalkingTrader2::GetParentScript() const
{
    return &ParentClass;
}

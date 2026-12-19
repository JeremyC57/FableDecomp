// NScript::CV_BeggarAndChildScript::CBeggarBully::GetParentScript -- returns the owning level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CBeggarBully@CV_BeggarAndChildScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E5B370, 4 bytes, thiscall. Slot 3 of the entity vtable 0x012E6C1C (read from retail .rdata).
// Identity: PDB ?GetParentScript@CBeggarBully@CV_BeggarAndChildScript@NScript@@UBEPAVCScriptBase@@XZ (the header declares the override); the slot is in LEFT_SMALL (data-referenced only).
//   New manifest row (missing-code round, kit MC3_ENTITY_1); shared header engine/CV_BeggarAndChildScript.h.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CV_BEGGARANDCHILDSCRIPT_ENTITY_MAINS
#define FABLE_RETAIL_CV_BEGGARANDCHILDSCRIPT_BEGGARBULLY_CTOR
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CV_BeggarAndChildScript.h"
CScriptBase* NScript::CV_BeggarAndChildScript::CBeggarBully::GetParentScript() const
{
    return ParentClass;
}

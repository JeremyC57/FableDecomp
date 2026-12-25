// NScript::CQ_MinionCampScript::CMC_Minion::GetParentScript() const -- the entity's parent level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CMC_Minion@CQ_MinionCampScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D9F150, 4 bytes: mov eax,[ecx+14h]; ret.
// Identity (naming wave 35, family ent): reg 00d9e781 "MC_Minion" in 00d9e5e0; Alloc 00d9f0b0; vtable 012d6dac slot 3; PDB ?GetParentScript@CMC_Minion@CQ_MinionCampScript@NScript@@; refs=1; was sub_00d9f150.
//   ?GetParentScript@CMC_Minion@CQ_MinionCampScript@NScript@@UBEPAVCScriptBase@@XZ in FableWin.pdb (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv).
// Was: Member getter at this+0x14. __fastcall this=ecx. pack(1) keeps the field at the retail byte offset (natural alignment would shift an odd one). (catalog stand-in _gapscan, Leaf none).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CMC_MINION
#define FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CMC_MINION_CTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_MinionCampScript.h"

CScriptBase* NScript::CQ_MinionCampScript::CMC_Minion::GetParentScript() const
{
    return &ParentClass;
}

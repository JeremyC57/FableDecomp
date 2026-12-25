// NScript::CQ_MinionClifftopChaseScript::CMinionFieldGenerator::GetParentScript() const -- the entity's parent level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CMinionFieldGenerator@CQ_MinionClifftopChaseScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DA5BE0, 4 bytes: mov eax,[ecx+14h]; ret.
// Identity (naming wave 35, family ent): reg 00da388e "MinionFieldGenerator" in 00da34b0; Alloc 00da5b40; vtable 012d7564 slot 3; PDB ?GetParentScript@CMinionFieldGenerator@CQ_MinionClifftopChaseScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was sub_00da5be0.
//   ?GetParentScript@CMinionFieldGenerator@CQ_MinionClifftopChaseScript@NScript@@UBEPAVCScriptBase@@XZ in FableWin.pdb (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv).
// Was: Member getter at this+0x14. __fastcall this=ecx. pack(1) keeps the field at the retail byte offset (natural alignment would shift an odd one). (catalog stand-in _gapscan, Leaf none).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_CMINIONFIELDGENERATOR
#define FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_CMINIONFIELDGENERATOR_CTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_MinionClifftopChaseScript.h"

CScriptBase* NScript::CQ_MinionClifftopChaseScript::CMinionFieldGenerator::GetParentScript() const
{
    return &ParentClass;
}

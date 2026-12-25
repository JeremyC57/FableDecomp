// NScript::CQ_UndeadRisingScript::CUndeadRisingZombieAttackerBoss::GetParentScript() const -- the entity's parent level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CUndeadRisingZombieAttackerBoss@CQ_UndeadRisingScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E0D630, 4 bytes: mov eax,[ecx+14h]; ret.
// Identity (naming wave 35, family ent): reg 00e0b28e "UndeadRisingZombieAttackerBoss" in 00e0b160; Alloc 00e0d590; vtable 012dffdc slot 3; PDB ?GetParentScript@CUndeadRisingZombieAttackerBoss@CQ_UndeadRisingScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was sub_00e0d630.
//   ?GetParentScript@CUndeadRisingZombieAttackerBoss@CQ_UndeadRisingScript@NScript@@UBEPAVCScriptBase@@XZ in FableWin.pdb (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv).
// Was: Member getter at this+0x14. __fastcall this=ecx. pack(1) keeps the field at the retail byte offset (natural alignment would shift an odd one). (catalog stand-in _gapscan, Leaf none).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_UNDEADRISINGSCRIPT_CUNDEADRISINGZOMBIEATTACKERBOSS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_UndeadRisingScript.h"

CScriptBase* NScript::CQ_UndeadRisingScript::CUndeadRisingZombieAttackerBoss::GetParentScript() const
{
    return ParentClass;
}

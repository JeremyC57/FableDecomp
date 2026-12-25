// NScript::CQ_NewOakValeIntroScript::CNOVI_Barrel::GetParentScript() const -- the entity's parent level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CNOVI_Barrel@CQ_NewOakValeIntroScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DB7DA0, 4 bytes: mov eax,[ecx+14h]; ret.
// Identity (naming wave 35, family ent): reg 00dac045 "NOVI_Barrel" in 00dabac0; Alloc 00db7d00; vtable 012d94f0 slot 3; PDB ?GetParentScript@CNOVI_Barrel@CQ_NewOakValeIntroScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was sub_00db7da0.
//   ?GetParentScript@CNOVI_Barrel@CQ_NewOakValeIntroScript@NScript@@UBEPAVCScriptBase@@XZ in FableWin.pdb (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv).
// Was: Member getter at this+0x14. __fastcall this=ecx. pack(1) keeps the field at the retail byte offset (natural alignment would shift an odd one). (catalog stand-in _gapscan, Leaf none).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_ENTITIES3
#define FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_ENTITIES3_CTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_NewOakValeIntroScript.h"

CScriptBase* NScript::CQ_NewOakValeIntroScript::CNOVI_Barrel::GetParentScript() const
{
    return &ParentClass;
}

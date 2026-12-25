// NScript::CQ_TraderConflictGoodScript::CTraderToRescue::GetParentScript() const -- the entity's parent level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CTraderToRescue@CQ_TraderConflictGoodScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DFB0F0, 4 bytes: mov eax,[ecx+14h]; ret.
// Identity (naming wave 35, family ent): reg 00dfa49c "TraderToRescue" in 00dfa450; Alloc 00dfb050; vtable 012dec68 slot 3; PDB ?GetParentScript@CTraderToRescue@CQ_TraderConflictGoodScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was sub_00dfb0f0.
//   ?GetParentScript@CTraderToRescue@CQ_TraderConflictGoodScript@NScript@@UBEPAVCScriptBase@@XZ in FableWin.pdb (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv).
// Was: Member getter at this+0x14. __fastcall this=ecx. pack(1) keeps the field at the retail byte offset (natural alignment would shift an odd one). (catalog stand-in _gapscan, Leaf none).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_TRADERCONFLICTGOODSCRIPT_TRADERTORESCUE
#define FABLE_RETAIL_CQ_TRADERCONFLICTGOODSCRIPT_TRADERTORESCUE_CTOR
#define FABLE_RETAIL_CQ_TRADERCONFLICTGOODSCRIPT_CTRADERTORESCUE_VIRTUALS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_TraderConflictGoodScript.h"

CScriptBase* NScript::CQ_TraderConflictGoodScript::CTraderToRescue::GetParentScript() const
{
    return &ParentClass;
}

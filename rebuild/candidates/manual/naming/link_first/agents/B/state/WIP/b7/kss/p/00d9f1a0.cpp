// NScript::CQ_MinionCampScript::CMC_Minion::OnPredicateFail() -- the entity is gone: tell the camp script that one minion was killed
// Leaf: ?OnPredicateFail@CMC_Minion@CQ_MinionCampScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D9F1A0, 8 bytes: `mov ecx,[ecx+14h] ; jmp 0x00D9F1B0` (a void call in tail position).
// Name: slot 5 of the entity's vftable 0x012D6DAC (its only reference), OnPredicateFail in every entity class (engine/CEntityScriptBase.h); Ego_r.pdb and
//   FableWin.pdb list the override for this class. The jump goes to the landed CQ_MinionCampScript::OnMinionKilled on ParentClass (+0x14).
// Model: engine/CQ_MinionCampScript.h (opt-in FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CMC_MINION).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CMC_MINION
#include "engine/CQ_MinionCampScript.h"
void NScript::CQ_MinionCampScript::CMC_Minion::OnPredicateFail()
{
    ParentClass->OnMinionKilled();
}

// NScript::CQ_MinionCampScript::CMC_Minion::OnPredicateFail() -- a minion was killed: tell the script
// Leaf: ?OnPredicateFail@CMC_Minion@CQ_MinionCampScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D9F1A0.
// Name: slot 5 of the entity class table (Ego_r.pdb and FableWin.pdb name sets); the class body is the shared engine/CQ_MinionCampScript.h (C_SCRIPTNAMES_1).
// a void member->void member forward, so retail is `mov ecx,[ecx+d]; jmp rel32`.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_MINIONSPAWN
#define FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CMC_MINION
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_MinionCampScript.h"
#include "engine/CGameScriptInterfaceBase.h"

void NScript::CQ_MinionCampScript::CMC_Minion::OnPredicateFail()
{
    ParentClass.OnMinionKilled();
}

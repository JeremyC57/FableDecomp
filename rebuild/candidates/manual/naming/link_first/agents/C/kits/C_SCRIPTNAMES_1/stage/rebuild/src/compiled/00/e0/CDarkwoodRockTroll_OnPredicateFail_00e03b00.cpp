// NScript::CQ_TraderEscortScript::CDarkwoodRockTroll::OnPredicateFail() -- the rock troll was killed while the escort waited for it: new objective
// Leaf: ?OnPredicateFail@CDarkwoodRockTroll@CQ_TraderEscortScript@NScript@@EAEXXZ
// Name: slot 5 of the entity class table (Ego_r.pdb and FableWin.pdb name sets); the class body is the shared engine/CQ_TraderEscortScript.h (C_SCRIPTNAMES_1).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E03B00, length 226 bytes (+ int3 padding), `ret`.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0 (literals "" @ 0x0122D70E, "BarrowFields" @ 0x012C5D94,
// "TEXT_QUEST_DARKWOOD_TRADER_ESCORT_OBJECTIVE_03" @ 0x012DF66C), ~CCharString @ 0x0099EAE0, CScriptThing slot 18
// MsgIsKilledBy(const CCharString&) (+0x48), CGameScriptInterface slot 655 GetActiveQuestName() (+0xa3c, by value) and
// slot 296 SetQuestCardObjective(4 x const CCharString&) (+0x4a0).
// Layout = Ego_r.pdb CDarkwoodRockTroll (32 bytes): CEntityScriptBase {vptr, Game +4, CScriptThing Me +8},
// ParentClass +0x14 (CQ_TraderEscortScript; its byte +0x55 is an unnamed PDB pad, named descriptively), PMasterData +0x18,
// HealthBarID +0x1c. Same TU family as the landed CTraderToRescue::OnPredicateFail (0x00DFB100).
// Shape: one `if (killed-by // Shape: the killed-by string is a named local in its own block with the bool (bl) declared outside; the three literal// Shape: the killed-by string is a named local in its own block with the bool (bl) declared outside; the three literal flag)` condition: the "" temporary is destroyed after the bool is formed in bl (the
// conditional form also gives the dead zero store at the result slot); the three literal
// arguments are implicit conversion temporaries built right to left before the GetActiveQuestName call, whose result
// is the first argument; the vtable of the second call is fetched (edi) before the first call.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_TraderEscortScript.h"
#include "engine/CGameScriptInterfaceBase.h"

void NScript::CQ_TraderEscortScript::CDarkwoodRockTroll::OnPredicateFail()
{
    if (Me.MsgIsKilledBy("") && ParentClass.TradersShouldBeScared)
    {
        Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_DARKWOOD_TRADER_ESCORT_OBJECTIVE_03", "BarrowFields", "BarrowFields");
        ParentClass.TradersShouldBeScared = false;
    }
}

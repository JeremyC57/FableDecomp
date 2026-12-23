// NScript::CV_MurderTwistFinalScript::CMurderTwistAssassin::OnPredicateFail() -- the assassin was killed: next quest state, morality, renown, proof of the kill and a new objective for the hero
// Leaf: ?OnPredicateFail@CMurderTwistAssassin@CV_MurderTwistFinalScript@NScript@@EAEXXZ
// Name: slot 5 of the entity class table (Ego_r.pdb and FableWin.pdb name sets); the class body is the shared engine/CV_MurderTwistFinalScript.h (C_SCRIPTNAMES_1).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EB3D10, 300 bytes, plain `ret` (virtual).
// Callees: CScriptThing slot 18 MsgIsKilledBy(const CCharString&) (+0x48) on the entity's own thing (+8); CCharString(const
//   char*, long) 0x0099EBF0, ~CCharString 0x0099EAE0; CDefString::GetString() 0x00415D70; CGameScriptInterface
//   (ghidra_out/cgsi_slots_aligned.tsv) slots 156 GiveHeroMorality(float) (+0x270) 0x00899EF0, 161 GiveHeroRenownPoints(long)
//   (+0x284) 0x008990C0, 121 GiveHeroObject(const CCharString&, long, bool) (+0x1e4) 0x008902E0, 655 GetActiveQuestName()
//   (+0xa3c, CCharString by value) 0x00891880 and 296 SetQuestCardObjective(4 x const CCharString&) (+0x4a0) 0x00896A30.
//   String "" 0x0122D70E.
// Data: the script def 0x0143E90C: morality +0x704 (float), renown +0x714 (long), reward object +0x718 (CDefString).
// Layout (as the landed CV_SickChildScript::CWomanToAttract::OnPredicateFail 0x00ECD390): interface +4, Me +8,
//   ParentClass +0x14 (its quest state long at +0x4c).
// Shape: the slot-296 vtable is fetched before the nested slot-655 call (plain nested call); the three literal temporaries
//   (the objective's trailing arguments) are built right to left before the quest-name result slot is pushed.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_GETSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CV_MURDERTWISTFINALSCRIPT_ASSASSIN
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CV_MurderTwistFinalScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/fable_script_def_global.h"

void NScript::CV_MurderTwistFinalScript::CMurderTwistAssassin::OnPredicateFail()
{
    if (Me.MsgIsKilledBy("")) {
        ParentClass->AssassinState = static_cast<CV_MurderTwistFinalScript::EAssassinState>(4);
        Game->GiveHeroMorality(pGlobalScriptDef->HeroKillsAssassinMorality);
        Game->GiveHeroRenownPoints(pGlobalScriptDef->HeroKillsAssassinRenown);
        Game->GiveHeroObject(pGlobalScriptDef->HeroKillsAssassinProofOfKill, -1, false);
        Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_MURDER_TWIST_OBJECTIVE_RETURN", "OakBay", "");
    }
}

// NScript::CV_AssassinAttacksScript::WatchForQuestComplete() -- wait (one script frame at a time) until every region's assassin kill
//   count has reached its maximum (QuestComplete), mark the active quest completed, wait for the rewards, then deactivate the
//   activation quest and the active quest
// Leaf: ?WatchForQuestComplete@CV_AssassinAttacksScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E39650, 304 bytes.
// Identity: Ego_r.pdb + FableWin.pdb ?WatchForQuestComplete@CV_AssassinAttacksScript@NScript@@QAEXXZ (tier 1b: bound by landed callers).
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0 ("V_AssassinAttacks_Activate" 0x012E3648);
//   CScriptBase::IsActiveThreadTerminating 0x00CB7940; CGameScriptInterface NewScriptFrame (slot 7), DeactivateQuestLater (slot 281),
//   SetQuestAsCompleted (slot 288), GetActiveQuestName (slot 655) through Game +0x40.
// Layout (engine/CV_AssassinAttacksScript.h): RegionInfo[5] +0x58 (16 bytes each: count +4, max +8), QuestComplete +0xb4,
//   RewardsGiven +0xb5. Retail tests the regions in the order KnotholeGlade, PrisonPath, DesertedFarm, Witchwood, HookCoast.
// Model: engine/CV_AssassinAttacksScript.h, add-only opt-in FABLE_RETAIL_CV_ASSASSINATTACKSSCRIPT_WATCHFORQUESTCOMPLETE (declaration).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_ASSASSINATTACKSSCRIPT_WATCHFORQUESTCOMPLETE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CV_AssassinAttacksScript.h"
#include "engine/CGameScriptInterface.h"

void NScript::CV_AssassinAttacksScript::WatchForQuestComplete()
{
    if (IsActiveThreadTerminating())
        return;
    while (!(QuestComplete = RegionInfo[AA_LocationKnotholeGlade].count >= RegionInfo[AA_LocationKnotholeGlade].max
                          && RegionInfo[AA_LocationPrisonPath].count >= RegionInfo[AA_LocationPrisonPath].max
                          && RegionInfo[AA_LocationDesertedFarm].count >= RegionInfo[AA_LocationDesertedFarm].max
                          && RegionInfo[AA_LocationWitchwood].count >= RegionInfo[AA_LocationWitchwood].max
                          && RegionInfo[AA_LocationHookCoast].count >= RegionInfo[AA_LocationHookCoast].max)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->SetQuestAsCompleted(Game->GetActiveQuestName(), false, false, false);
    while (!RewardsGiven) {   // WAIT_UNTIL(RewardsGiven)
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->DeactivateQuestLater("V_AssassinAttacks_Activate", 0);
    Game->DeactivateQuestLater(Game->GetActiveQuestName(), 0);
}
// NScript::CQ_TraderConflictGoodScript::WatchForTradersFreed() -- wait until a trader follows the hero, set the quest card objective
// (lead the traders out through BanditCampEntrance) and activate Q_TraderConflictGood_Extras; then, each frame until three traders reached
// the teleporter: while fewer traders reached it than follow the hero, re-set that objective, run AttackPeople and, once all creatures
// are dead, wait for the next region transition (EnteredNewRegion, cleared after); otherwise, once per change, count the
// "TraderToRescue" things and set the 03A / 03B single / plural objective that fits the loaded region (BanditCampEntrance, else
// BanditCampCentre), the trader count and whether fewer than two reached the teleporter.
// Leaf: ?WatchForTradersFreed@CQ_TraderConflictGoodScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DFCC10, 2541 bytes, thiscall, plain `ret`, no EH frame; ebp = 0, bl = the objective-set flag.
// Identity: Ego_r.pdb + FableWin.pdb ?WatchForTradersFreed@CQ_TraderConflictGoodScript@NScript@@QAEXXZ (declared in
//   engine/CQ_TraderConflictGoodScript.h at 0x00DFCC10).
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CScriptBase::IsActiveThreadTerminating 0x00CB7940,
//   AttackPeople 0x00DFD600 (landed), AreAllThingsInVectorDead (__fastcall) 0x00CBED00, vector<CScriptThing>::~vector 0x008AC970 (out of
//   line); through the interface (+0x40) NewScriptFrame (7), IsRegionLoaded (12), GetAllThingsWithScriptName (75), ActivateQuest (276),
//   SetQuestCardObjective (296), GetActiveQuestName (655).
// Layout: engine/CQ_TraderConflictGoodScript.h: AllCreatures +0x48, TradersFollowing +0x54, TradersReachedTeleporter +0x58,
//   EnteredNewRegion +0x61.
// Shape: plain generated-script loops; the size tests read one size() (CSE) in the BanditCampEntrance chain (== 1 / 2 / 3) and
//   == 1 / > 1 / else in the BanditCampCentre one (retail's unsigned jbe). The flag is set after both region chains, before the
//   vector's scope ends (retail sets bl at 0x00DFD5C6 on every path, the region-not-loaded one included).
// Local names are descriptive (objectiveUpdated, traders).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#include "fable_compiler.h"
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CLevelScriptBase.h"
#include "stlport/fable_containers.h"
inline CScriptThing::~CScriptThing() {}
inline CScriptThing::CScriptThing() { }
#include "engine/CQ_TraderConflictGoodScript.h"
#include "engine/fable_script_thing_predicates.h"

void NScript::CQ_TraderConflictGoodScript::WatchForTradersFreed()
{
    while (TradersFollowing <= 0) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
    }
    if (IsActiveThreadTerminating()) return;
    Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_TRADER_CONFLICT_GOOD_OBJECTIVE_02", "BanditCampEntrance", "BanditCampEntrance");
    Game->ActivateQuest("Q_TraderConflictGood_Extras");
    bool objectiveUpdated = false;
    while (TradersReachedTeleporter < 3) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
        if (TradersReachedTeleporter < TradersFollowing) {
            if (IsActiveThreadTerminating()) return;
            Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_TRADER_CONFLICT_GOOD_OBJECTIVE_02", "BanditCampEntrance", "BanditCampEntrance");
            objectiveUpdated = false;
            AttackPeople();
            if (AreAllThingsInVectorDead(AllCreatures)) {
                if (IsActiveThreadTerminating()) return;
                while (!EnteredNewRegion) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating()) return;
                }
                if (IsActiveThreadTerminating()) return;
                EnteredNewRegion = false;
            }
        } else if (!objectiveUpdated) {
            if (IsActiveThreadTerminating()) return;
            std::vector<CScriptThing> traders;
            Game->GetAllThingsWithScriptName("TraderToRescue", traders);
            if (Game->IsRegionLoaded("BanditCampEntrance")) {
                if (IsActiveThreadTerminating()) return;
                if (traders.size() == 1) {
                    if (IsActiveThreadTerminating()) return;
                    if (TradersReachedTeleporter < 2) {
                        if (IsActiveThreadTerminating()) return;
                        Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_TRADER_CONFLICT_GOOD_OBJECTIVE_03B_PLURAL", "BanditCampCentre", "BanditCampEntrance");
                    } else {
                        if (IsActiveThreadTerminating()) return;
                        Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_TRADER_CONFLICT_GOOD_OBJECTIVE_03B_SINGLE", "BanditCampCentre", "BanditCampEntrance");
                    }
                } else if (traders.size() == 2) {
                    if (IsActiveThreadTerminating()) return;
                    if (TradersReachedTeleporter < 2) {
                        if (IsActiveThreadTerminating()) return;
                        Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_TRADER_CONFLICT_GOOD_OBJECTIVE_03A_SINGLE", "BanditCampEntrance", "BanditCampEntrance");
                    } else {
                        if (IsActiveThreadTerminating()) return;
                        Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_TRADER_CONFLICT_GOOD_OBJECTIVE_03B_SINGLE", "BanditCampCentre", "BanditCampEntrance");
                    }
                } else if (traders.size() == 3) {
                    if (IsActiveThreadTerminating()) return;
                    if (TradersReachedTeleporter < 2) {
                        if (IsActiveThreadTerminating()) return;
                        Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_TRADER_CONFLICT_GOOD_OBJECTIVE_03A_PLURAL", "BanditCampEntrance", "BanditCampEntrance");
                    } else {
                        if (IsActiveThreadTerminating()) return;
                        Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_TRADER_CONFLICT_GOOD_OBJECTIVE_03A_SINGLE", "BanditCampEntrance", "BanditCampEntrance");
                    }
                }
            } else if (Game->IsRegionLoaded("BanditCampCentre")) {
                if (IsActiveThreadTerminating()) return;
                if (traders.size() == 1) {
                    if (IsActiveThreadTerminating()) return;
                    Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_TRADER_CONFLICT_GOOD_OBJECTIVE_03B_SINGLE", "BanditCampCentre", "BanditCampEntrance");
                } else if (traders.size() > 1) {
                    if (IsActiveThreadTerminating()) return;
                    Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_TRADER_CONFLICT_GOOD_OBJECTIVE_03B_PLURAL", "BanditCampCentre", "BanditCampEntrance");
                } else {
                    if (IsActiveThreadTerminating()) return;
                    if (TradersReachedTeleporter < 2) {
                        if (IsActiveThreadTerminating()) return;
                        Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_TRADER_CONFLICT_GOOD_OBJECTIVE_03A_SINGLE", "BanditCampEntrance", "BanditCampEntrance");
                    } else {
                        if (IsActiveThreadTerminating()) return;
                        Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_TRADER_CONFLICT_GOOD_OBJECTIVE_03A_PLURAL", "BanditCampEntrance", "BanditCampEntrance");
                    }
                }
            }
            objectiveUpdated = true;
        }
    }
    if (IsActiveThreadTerminating()) return;
}
// Diagnostic control. VC7.1 13.10.3077 /O2 /Oy /W3 /D_USE_ANSI_CPP.
 // CQ_TraderConflictEvilScript::Main at 00DF6010. One address byte differs.
 // The nine guarded for loops and their local types/names come from the original PDB and executable.
 // Six dead assertions are inherited from the landed source. Their conditions are inferred.
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#define FABLE_RETAIL_NSCRIPT
#include "engine/CCountedPointer.h"
namespace NScript { class CPredicateBase; }
template<> CCountedPointer<const NScript::CPredicateBase>::~CCountedPointer();
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "fable_assert.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_TraderConflictEvilScript.h"
#include "engine/CEntityScriptBinding.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc.h"
#include "engine/fable_script_distance.h"
#include "engine/EHeroAbility.h"
inline CScriptThing::~CScriptThing() { }
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline bool CScriptThing::operator==(const CScriptThing& other) const { return PImp->IsEqualTo(*other.PImp); }
FABLE_FORCEINLINE CCharString CScriptThing::GetDataString() const
{
    if (PImp.IsNull()) {
        if (0) {
            if (GFAssertFailed("", "This script thing is not valid!", __FILE__, __LINE__) && IsDebuggerPresent())
                __debugbreak();
        }
        return NullString;
    }
    return PImp->GetDataString();
}


void NScript::CQ_TraderConflictEvilScript::Main()
{
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_TraderConflictEvilScript>("TC_GuardSpawnPoint", this, &CTC_GuardSpawnPoint::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_TraderConflictEvilScript>("TC_BanditFollower", this, &CTC_BanditFollower::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_TraderConflictEvilScript>("TC_BanditFighter", this, &CTC_BanditFighter::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_TraderConflictEvilScript>("TC_Villager", this, &CTC_Villager::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_TraderConflictEvilScript>("IsAGuard", this, &CIsAGuard::Alloc, 0));
    PostAddScriptedEntities();
    Game.PostAddScriptedEntities();
    while (!Game.IsRegionLoaded("BarrowFields")) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game.DeactivateQuest("V_SickChildBarrowFields", 0);
    Game.RepopulateVillage(Game.GetThingWithScriptName("VILLAGE_BARROWFIELDS"));
    Game.EntitySetAsOpinionSource(Game.GetHero(), "OPINION_SOURCE_VILLAGER_TRADER_CONFLICT_EVIL");
    Game.SetGuardsIgnoreCrimes(true);
    Game.EnableGuards(Game.GetThingWithScriptName("VILLAGE_BARROWFIELDS"), false);
    std::vector<CScriptThing> BrownBeds;
    long NumBrownBeds = Game.GetAllThingsWithDefName("OBJECT_BS_SLUM_BED_BROWN_01", BrownBeds);
    if (false) {} else for (long i = 0; i < NumBrownBeds; ++i) {
        if (IsActiveThreadTerminating())
            return;
        Game.SetThingAsUsable(BrownBeds[i], false);
    }
    if (IsActiveThreadTerminating())
        return;
    UpdateLiveEnemies();
    CScriptThing StartMarker = Game.GetNearestWithScriptName(Game.GetHero(), "TC_IntroCSHeroPos");
    if (StartMarker.GetDataString() == "SOUTH") {
        if (IsActiveThreadTerminating())
            return;
        PlayCutscene("CS_TRADERCON_EVIL_INTRO_SOUTH");
    }
    else {
        if (IsActiveThreadTerminating())
            return;
        PlayCutscene("CS_TRADERCON_EVIL_INTRO_NORTH");
    }
    if (!QuestStartScreened) {
        if (IsActiveThreadTerminating())
            return;
        Game.KickOffQuestStartScreen(Game.GetActiveQuestName(), true, false);
        QuestStartScreened = true;
    }
    Game.FadeScreenIn();
    Game.OverrideMusic((EMusicSetType)23, false, false);
    AddSpawnedFunction(new CSpawnedFunc<CQ_TraderConflictEvilScript>("WatchTimeLimit", 0, this, &CQ_TraderConflictEvilScript::WatchTimeLimit), CCharString(""));
    long ShopkeeperToKill = 0;
    if (false) {} else for (long i = 0; i < AllCreatures.size(); ++i) {
        if (IsActiveThreadTerminating())
            return;
        Game.SetCombatNearbyBreakOffRange(AllCreatures[i], 10.0f);
        Game.EntitySetInFaction(AllCreatures[i], "FACTION_MONSTERS");
        Game.MiniMapAddMarker(AllCreatures[i], "HUD_ORB_RED_SMALL");
        Game.EntitySetSleepEnabled(AllCreatures[i], false);
        if (!(AllCreatures[i].GetName() == "IsAGuard")) {
            if (IsActiveThreadTerminating())
                return;
            if (AllCreatures[i].GetDefName() == "CREATURE_OAKVALE_VILLAGER_MALE_SHOPKEEPER") {
                if (IsActiveThreadTerminating())
                    return;
                CScriptThing NewTrader = Game.CreateCreature("CREATURE_OAKVALE_VILLAGER_MALE_FAKE_SHOPKEEPER", AllCreatures[i].GetPos(), "TC_Villager", false);
                ++ShopkeeperToKill;
                Game.SetCombatNearbyBreakOffRange(NewTrader, 10.0f);
                Game.EntitySetInFaction(NewTrader, "FACTION_MONSTERS");
                Game.MiniMapAddMarker(NewTrader, "HUD_ORB_RED_SMALL");
                Game.EntitySetSleepEnabled(NewTrader, false);
                Game.EntitySetStategroupEnabled(NewTrader, "SG_MINION_SLEEP", false);
            }
            Game.EntitySetStategroupEnabled(AllCreatures[i], "SG_MINION_HAWKING_FROM_STALL", false);
            Game.EntitySetStategroupEnabled(AllCreatures[i], "SG_SELL_TO_BUYER", false);
            Game.EntitySetStategroupEnabled(AllCreatures[i], "SG_OPEN_AND_CLOSE_SHOP", false);
            Game.EntitySetStategroupEnabled(AllCreatures[i], "SG_SETUP_WARES", false);
            Game.EntitySetStategroupEnabled(AllCreatures[i], "SG_MINION_SLEEP", false);
        }
    }
    if (IsActiveThreadTerminating())
        return;
    if (false) {} else for (long i = 0; i < ShopkeeperToKill; ++i) {
        if (IsActiveThreadTerminating())
            return;
        if (false) {} else for (long j = 0; j < AllCreatures.size(); ++j) {
            if (IsActiveThreadTerminating())
                return;
            if (AllCreatures[i].GetDefName() == "CREATURE_OAKVALE_VILLAGER_MALE_SHOPKEEPER") {
                if (IsActiveThreadTerminating())
                    return;
                if (false) {} else for (std::vector<CScriptThing>::iterator it = AllCreatures.begin(); it != AllCreatures.end(); ++it) {
                    if (AllCreatures[i] == *it) {
                        AllCreatures.erase(it);
                        break;
                    }
                }
                break;
            }
        }
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    UpdateLiveEnemies();
    InitialNumberInRegion = AllCreatures.size();
    Game.DisplayQuestInfo(true);
    CounterID = Game.AddQuestInfoCounter("HUD_QUEST_ICON_GUARD", 25, 1.0f);
    Game.UpdateQuestInfoCounter(CounterID, AllCreatures.size() - InitialNumberInRegion - NumberSpawned + 25, -1);
    CScriptThing BanditFollower = Game.GetThingWithScriptName("TC_BanditFollower");
    while ((long)AllCreatures.size() - InitialNumberInRegion - NumberSpawned + 25 > 0) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        if (false) {} else for (long i = 0; i < AllCreatures.size(); ++i) {
            if (IsActiveThreadTerminating())
                return;
            if (AllCreatures[i].MsgIsHitBy("SCRIPT_NAME_HERO") || (AllCreatures[i].MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !AllCreatures[i].MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO")) || IsDistanceBetweenThingsUnder(AllCreatures[i], BanditFollower, 10.0f)) {
                if (IsActiveThreadTerminating())
                    return;
                if (false) {} else for (long j = 0; j < AllCreatures.size(); ++j) {
                        if (IsActiveThreadTerminating())
                            return;
                        if (IsDistanceBetweenThingsUnder(AllCreatures[i], AllCreatures[j], 10.0f) && AllCreatures[j].GetName() == "IsAGuard") {
                            if (IsActiveThreadTerminating())
                                return;
                            Game.GiveThingBestEnemyTarget(AllCreatures[j], Game.GetHero());
                            // Inferred: dead release assert (1 of 6, see header).
                            FABLE_RETAIL_ASSERT(AllCreatures[j].GetName() == "IsAGuard");
                        }
                }
            }
            if (AllCreatures[i].MsgIsHitBy("TC_BanditFighter") || (AllCreatures[i].MsgIsHitByAnySpecialAbilityFrom("TC_BanditFighter") && !AllCreatures[i].MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
                if (IsActiveThreadTerminating())
                    return;
                CScriptThing Bandit = Game.GetNearestWithScriptName(AllCreatures[i], "TC_BanditFighter");
                // Inferred: dead release assert (1 of 6, see header).
                FABLE_RETAIL_ASSERT(Bandit.GetName() == "TC_BanditFighter");
                if (false) {} else for (long j = 0; j < AllCreatures.size(); ++j) {
                    if (IsActiveThreadTerminating())
                        return;
                    if (IsDistanceBetweenThingsUnder(AllCreatures[i], AllCreatures[j], 10.0f) && AllCreatures[j].GetName() == "IsAGuard") {
                        if (IsActiveThreadTerminating())
                            return;
                        Game.GiveThingBestEnemyTarget(AllCreatures[j], Bandit);
                        // Inferred: dead release assert (1 of 6, see header).
                        FABLE_RETAIL_ASSERT(AllCreatures[j].GetName() == "IsAGuard");
                    }
                }
            }
        }
        UpdateLiveEnemies();
        // Inferred: dead release assert (1 of 6, see header).
        FABLE_RETAIL_ASSERT(BanditFollower.GetName() == "TC_BanditFollower");
        Game.UpdateQuestInfoCounter(CounterID, AllCreatures.size() - InitialNumberInRegion - NumberSpawned + 25, -1);
    }
    if (IsActiveThreadTerminating())
        return;
    Game.RemoveQuestInfoElement(CounterID);
    // Inferred: dead release assert (1 of 6, see header).
    FABLE_RETAIL_ASSERT(BanditFollower.GetName() == "TC_BanditFollower");
    Game.StopOverrideMusic(false);
    MissionSucceeded = true;
    PlayCutscene("CS_TRADERCON_EVIL_OUTRO");
    // Inferred: dead release assert (1 of 6, see header).
    FABLE_RETAIL_ASSERT(Game.GetHero().GetName() == "SCRIPT_NAME_HERO");
    Game.EntityUnsetAsOpinionSource(Game.GetHero(), true);
    Game.SetGuardsIgnoreCrimes(false);
    if (false) {} else for (long i = 0; i < NumBrownBeds; ++i) {
        if (IsActiveThreadTerminating())
            return;
        Game.SetThingAsUsable(BrownBeds[i], true);
    }
    if (IsActiveThreadTerminating())
        return;
    Game.SetQuestAsCompleted(Game.GetActiveQuestName(), true, true, false);
    CCharString RegionName;
    if (Game.IsQuestActive("V_SickChild")) {
        if (IsActiveThreadTerminating())
            return;
        Game.ActivateQuest("V_SickChildBarrowFields");
    }
    Game.DeactivateQuestLater(Game.GetActiveQuestName(), 0);
}
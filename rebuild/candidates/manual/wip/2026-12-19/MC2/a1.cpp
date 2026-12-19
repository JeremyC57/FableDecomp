// Leaf: ?Main@CWhisperAlly@CQ_ArenaScript@NScript@@EAEXXZ
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_ASSIGNMENT
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
#include "engine/EHeroAbility.h"
#include "engine/EScriptingStateGroups.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/C3DVector.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CQ_ArenaScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CTimer.h"
#include "engine/CRGBColour.h"
#include "engine/ETargetingType.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/fable_script_distance.h"
#include "engine/TRetVoid.h"
#include "stlport/fable_map.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST=0, SCRIPT_AI_PRIORITY_LOW=1, SCRIPT_AI_PRIORITY_MEDIUM=2, SCRIPT_AI_PRIORITY_HIGH=3, SCRIPT_AI_PRIORITY_HIGHEST=4 };
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A
void FABLE_FASTCALL RunCutsceneMacro(const CCharString&, std::map<CCharString,CScriptGameResourceObjectScriptedThingBase>&, std::map<CCharString,bool>*, std::map<CCharString,CCharString>*, bool, bool);   // 0x00CBFB7D
inline CScriptThing::~CScriptThing() { }
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
FABLE_FORCEINLINE long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
extern CDefPointer<const CScriptDef> pGlobalScriptDef;   // 0x0143E90C
extern "C" int __cdecl rand(void);
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }
inline bool CScriptThing::IsDead() const { return !IsAlive(); }
inline CQ_SunnyvaleMasterData* NScript::CQ_ArenaScript::CWhisperAlly::GetMasterData() { return PMasterData; }
#define WA_T if (IsActiveThreadTerminating()) return _Fail_Val.Return()
#define WA_WAIT_UNTIL(cond) \
    while (!(cond)) { \
        Game->NewScriptFrame(); \
        WA_T; \
    } \
    WA_T
#define WA_START_SCRIPTING(thing, seh) \
    if (seh.IsValid()) seh.Release(); \
    WA_WAIT_UNTIL(Game->StartScriptingEntity(thing, seh, SCRIPT_AI_PRIORITY_HIGHEST))
#define WA_COUNT_CREATURES \
    TotalCreatures = 0; \
    if (false) {} else for (long i = 0; i < 3; i++) { \
        WA_T; \
        TotalCreatures += ParentClass.TotalCreatures[i]; \
    } \
    WA_T
#define WA_SAY(key) \
    { \
        long conversation = Game->AddNewConversation(Me, false, false); \
        Game->AddPersonToConversation(conversation, Game->GetHero()); \
        Game->AddLineToConversation(conversation, key, false, Me, Game->GetHero()); \
    }
#define WA_HIT_BY_HERO (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO")))
#define WA_FIGHT_CHATTER \
    if (SpeechTimer.GetTime() <= 0) { \
        WA_T; \
        if (Game->GetHealth(enemy) < 10.0f) { \
            WA_T; \
            WA_SAY("TEXT_QST_005_V2_ARENA_WHISPER_FIGHT_WINNING"); \
            SpeechTimer = 10; \
        } else if (Me.MsgIsHitBy("") && !Me.MsgIsHitBy("SCRIPT_NAME_HERO")) { \
            WA_T; \
            WA_SAY("TEXT_QST_005_V2_ARENA_WHISPER_FIGHT_BEEN_HIT"); \
            SpeechTimer = 10; \
        } else if (Me.MsgHitEnemyWithMeleeWeapon()) { \
            WA_T; \
            WA_SAY("TEXT_QST_005_V2_ARENA_WHISPER_FIGHT_HIT"); \
            SpeechTimer = 10; \
        } \
    }
#define WA_SPEAK(key, method) \
    seh_me.Speak(Game->GetHero(), key, method, false, true, false); \
    WA_WAIT_UNTIL(!seh_me.IsPerformingScriptTask())

void NScript::CQ_ArenaScript::CWhisperAlly::Main()
{
    TRetVoid _Fail_Val;
    CScriptGameResourceObjectScriptedThingBase seh_me;
    WA_WAIT_UNTIL(!ParentClass.WhisperNeededForCutscene);
    Game->EntitySetInFaction(Me, "FACTION_HERO");
    Game->EntitySetAsKillable(Me, false, false);
    Game->EntitySetAsToAddToComboMultiplierWhenHit(Me, false);
    Game->MiniMapAddMarker(Me, "HUD_ORB_GREEN_SMALL");
    Game->SetThingHasInformation(Me, false, true, false);
    Game->EntitySetTargetingType(Me, (ETargetingType)(TARGETING_TALKABLE | TARGETING_SHOOTABLE | TARGETING_MELEE));
    bool AttackingArenaEnemy = true;
    CTimer SpeechTimer;
    while (ParentClass.ArenaState != MAS_IN_ARENA_WHISPER) {
        Game->NewScriptFrame();
        WA_T;
        WA_START_SCRIPTING(Me, seh_me);
        long TotalCreatures;
        WA_COUNT_CREATURES;
        while (TotalCreatures == 0 && ParentClass.ArenaState != MAS_IN_ARENA_WHISPER) {
            Game->NewScriptFrame();
            WA_T;
            WA_COUNT_CREATURES;
            WA_START_SCRIPTING(Me, seh_me);
            if (rand() % 60 && !IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 5.0f)) {
                WA_T;
                seh_me.MoveToPosition(Game->GetHero().GetPos(), 3.0f, (EScriptEntityMoveType)1, false, true);
            }
            if (ParentClass.WhisperNeededForCutscene) {
                WA_T;
                if (seh_me.IsValid()) seh_me.Release();
                WA_WAIT_UNTIL(!ParentClass.WhisperNeededForCutscene);
                WA_START_SCRIPTING(Me, seh_me);
            }
            if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                WA_T;
                seh_me.ClearCommands();
                CScriptGameResourceObjectMovieBase speech_movie;
                Game->StartMovieSequence("", speech_movie);
                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                WA_SPEAK("TEXT_QST_005_V2_ARENA_WHISPER_FIGHT_CHAT", GROUP_SELECT_RANDOM);
            }
            if (WA_HIT_BY_HERO) {
                WA_T;
                Game->ModifyThingHealth(Me, 10000.0f, false);
                Game->EntitySetThingAsAllyOfThing(Me, Game->GetHero());
                Game->EntitySetThingAsAllyOfThing(Game->GetHero(), Me);
            }
        }
        WA_T;
        CScriptThing enemy = Game->GetNearestWithScriptName(Me, "ArenaEnemy");
        if (enemy.IsAlive()) {
            WA_T;
            Game->GiveThingBestEnemyTarget(Me, enemy);
        }
        if (seh_me.IsValid()) seh_me.Release();
        SpeechTimer = 10;
        while (TotalCreatures != 0 && ParentClass.ArenaState != MAS_IN_ARENA_WHISPER) {
            Game->NewScriptFrame();
            WA_T;
            if (WA_HIT_BY_HERO) {
                WA_T;
                Game->ModifyThingHealth(Me, 10000.0f, false);
                Game->EntitySetThingAsAllyOfThing(Me, Game->GetHero());
                Game->EntitySetThingAsAllyOfThing(Game->GetHero(), Me);
            }
            if (ParentClass.ArenaRound == 7) {
                WA_T;
                if (AttackingArenaEnemy) {
                    WA_T;
                    CScriptThing summoned = Game->GetNearestWithScriptName(Me, "SUMMONED_CREATURE");
                    if (summoned.IsAlive()) {
                        WA_T;
                        enemy = Game->GetNearestWithScriptName(Me, "SUMMONED_CREATURE");
                        Game->GiveThingBestEnemyTarget(Me, enemy);
                        AttackingArenaEnemy = false;
                    } else {
                        WA_T;
                        WA_FIGHT_CHATTER
                    }
                } else {
                    WA_T;
                    if (enemy.IsDead()) {
                        WA_T;
                        enemy = Game->GetNearestWithScriptName(Me, "SUMMONED_CREATURE");
                        if (enemy.IsAlive()) {
                            WA_T;
                            Game->GiveThingBestEnemyTarget(Me, enemy);
                            AttackingArenaEnemy = false;
                        } else {
                            WA_T;
                            enemy = Game->GetNearestWithScriptName(Me, "ArenaEnemy");
                            if (enemy.IsAlive()) {
                                WA_T;
                                Game->GiveThingBestEnemyTarget(Me, enemy);
                                AttackingArenaEnemy = true;
                            }
                        }
                    } else {
                        WA_T;
                        WA_FIGHT_CHATTER
                    }
                }
            } else {
                WA_T;
                if (enemy.IsDead()) {
                    WA_T;
                    enemy = Game->GetNearestWithScriptName(Me, "ArenaEnemy");
                    if (enemy.IsAlive()) {
                        WA_T;
                        Game->GiveThingBestEnemyTarget(Me, enemy);
                    } else {
                        WA_T;
                        enemy = Game->GetNearestWithScriptName(Me, "SUMMONED_CREATURE");
                        if (enemy.IsAlive()) {
                            WA_T;
                            Game->GiveThingBestEnemyTarget(Me, enemy);
                        }
                    }
                } else {
                    WA_T;
                    WA_FIGHT_CHATTER
                }
            }
            WA_COUNT_CREATURES;
        }
        WA_T;
    }
    WA_T;
    WA_WAIT_UNTIL(ParentClass.FinalBattleCS);
    if (seh_me.IsValid()) seh_me.Release();
    Game->ClearThingHasInformation(Me);
    Game->EntitySetInFaction(Me, "FACTION_MONSTER");
    Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
    Game->EntityUnsetThingAsAllyOfThing(Me, Game->GetHero());
    Game->EntityUnsetThingAsAllyOfThing(Game->GetHero(), Me);
    Game->ClearThingHasInformation(Me);
    Game->EntitySetTargetingType(Me, (ETargetingType)(TARGETING_TALKABLE | TARGETING_SHOOTABLE | TARGETING_MELEE | TARGETING_ZTARGETING));
    Game->ModifyThingHealth(Me, 10000.0f, false);
    long HealthBar = Game->AddQuestInfoBarHealth(Me, CRGBColour(255, 255, 0, 255), "HUD_WHISPER_ICON", 1.0f);
    long MaxHealth = (long)Game->GetHealth(Me);
    bool SaidQuarter = false;
    bool SaidHalf = false;
    long YieldHealth = (long)(Game->GetHealth(Me) / 4.0);
    CTimer FinalBattleTimer;
    FinalBattleTimer = 0;
    while (Game->GetHealth(Me) > YieldHealth) {
        Game->NewScriptFrame();
        WA_T;
        if (Game->GetHealth(Me) < MaxHealth * 3 / 4 && !SaidQuarter && FinalBattleTimer.GetTime() <= 5) {
            WA_T;
            WA_SAY("TEXT_QST_005_V2_ARENA_WHISPER_FINALBATTLE_QUARTER");
            SaidQuarter = true;
            FinalBattleTimer = 13;
        }
        if (Game->GetHealth(Me) < MaxHealth / 2 && !SaidHalf && FinalBattleTimer.GetTime() <= 5) {
            WA_T;
            WA_SAY("TEXT_QST_005_V2_ARENA_WHISPER_FINALBATTLE_HALF");
            SaidHalf = true;
            FinalBattleTimer = 13;
        }
        if (FinalBattleTimer.GetTime() <= 5) {
            WA_T;
            if (Me.MsgIsHitBy("")) {
                WA_T;
                WA_SAY("TEXT_QST_005_V2_ARENA_WHISPER_FIGHT_BEEN_HIT");
                FinalBattleTimer = 15;
            } else if (Me.MsgHitEnemyWithMeleeWeapon()) {
                WA_T;
                WA_SAY("TEXT_QST_005_V2_ARENA_WHISPER_FIGHT_HIT");
                FinalBattleTimer = 15;
            }
        } else if (FinalBattleTimer.GetTime() <= 0) {
            WA_T;
            WA_SAY("TEXT_QST_005_V2_ARENA_WHISPER_FIGHTING_HERO");
            FinalBattleTimer = 15;
        }
    }
    WA_T;
    Game->StopOverrideMusic(false);
    Game->ModifyThingHealth(Me, YieldHealth - Game->GetHealth(Me), false);
    Game->EntitySetInFaction(Me, "FACTION_HERO");
    Game->EntitySetThingAsAllyOfThing(Me, Game->GetHero());
    Game->EntitySetThingAsAllyOfThing(Game->GetHero(), Me);
    Game->EntitySetAsDamageable(Me, false);
    Game->RemoveQuestInfoElement(HealthBar);
    WA_START_SCRIPTING(Me, seh_me);
    {
        CScriptGameResourceObjectScriptedThingBase seh_hero;
        WA_START_SCRIPTING(Game->GetHero(), seh_hero);
        CScriptGameResourceObjectMovieBase movie;
        Game->StartMovieSequence("", movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
        mymap["Hero"] = seh_hero;
        mymap["Whisper"] = seh_me;
        RunCutsceneMacro("CS_ARENA_WHISPER_BEFORESTRIKE", mymap, 0, 0, false, true);
    }
    Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_ARENA_OBJECTIVE_04_ROUND_10", "Arena", "KnotholeGlade");
    Game->SetThingAsUsable(Game->GetThingWithScriptName("ArenaMainExit"), true);
    Game->OpenDoor(Game->GetThingWithScriptName("ArenaHeroGate"));
    bool Pleading = true;
    CTimer PleadTimer;
    PleadTimer = 0;
    long PleadNumber = 0;
    Game->EntitySetFacingAngleTowardsThing(Me, Game->GetHero(), false);
    Game->EntitySetFacingAngleTowardsThing(Game->GetHero(), Me, false);
    if (false) {} else for (;; Game->NewScriptFrame()) {
        WA_T;
        if (PleadTimer.GetTime() <= 0) {
            WA_T;
            long conversation = Game->AddNewConversation(Me, false, false);
            Game->AddPersonToConversation(conversation, Game->GetHero());
            switch (PleadNumber) {
            case 0:
                Game->AddLineToConversation(conversation, "TEXT_QST_005_V2_ARENA_WHISPER_FINALBATTLE_FIRST_PLEAD", false, Me, Game->GetHero());
                ++PleadNumber;
                break;
            case 1:
                Game->AddLineToConversation(conversation, "TEXT_QST_005_V2_ARENA_WHISPER_FINALBATTLE_SECOND_PLEAD", false, Me, Game->GetHero());
                ++PleadNumber;
                break;
            case 2:
                Game->AddLineToConversation(conversation, "TEXT_QST_005_V2_ARENA_WHISPER_FINALBATTLE_THIRD_PLEAD", false, Me, Game->GetHero());
                ++PleadNumber;
                break;
            case 3:
                Game->AddLineToConversation(conversation, "TEXT_QST_005_V2_ARENA_WHISPER_FINALBATTLE_FOURTH_PLEAD", false, Me, Game->GetHero());
                ++PleadNumber;
                break;
            case 4:
                Game->AddLineToConversation(conversation, "TEXT_QST_005_V2_ARENA_WHISPER_FINALBATTLE_FIFTH_PLEAD", false, Me, Game->GetHero());
                PleadNumber = 3;
                break;
            }
            PleadTimer = 10;
        }
        if (WA_HIT_BY_HERO) {
            WA_T;
            {
                CScriptGameResourceObjectMovieBase movie;
                Game->StartMovieSequence("", movie);
                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                if (Game->GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                    WA_SPEAK("TEXT_QST_005_V2_ARENA_WHISPER_FINALBATTLE_FINAL_LINE", GROUP_SELECT_NONE);
                }
                if (seh_me.IsValid()) seh_me.Release();
                Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
                Game->EntitySetAsDamageable(Me, true);
                Game->EntitySetInFaction(Me, "FACTION_MONSTER");
                Game->EntityUnsetThingAsAllyOfThing(Me, Game->GetHero());
                Game->EntityUnsetThingAsAllyOfThing(Game->GetHero(), Me);
            }
            Game->DisplayQuestInfo(true);
            long InfoBar = Game->AddQuestInfoBar((float)MaxHealth, 0.0f, CRGBColour(255, 0, 0, 255), CRGBColour(255, 0, 0, 255), "HUD_WHISPER_ICON", "", 1.0f);
            while (Game->GetHealth(Me) > 1.0f) {
                Game->NewScriptFrame();
                WA_T;
                Game->UpdateQuestInfoBar(InfoBar, Game->GetHealth(Me), -1.0f, -1.0f);
            }
            Game->DisplayQuestInfo(false);
            Game->RemoveQuestInfoElement(InfoBar);
            {
                CScriptGameResourceObjectScriptedThingBase seh_hero;
                CScriptGameResourceObjectScriptedThingBase seh_whisper;
                WA_START_SCRIPTING(Game->GetHero(), seh_hero);
                WA_START_SCRIPTING(Me, seh_whisper);
                Game->EntityTeleportToThing(Me, Game->GetThingWithScriptName("P_CROWD4"), false);
                std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
                mymap["Hero"] = seh_hero;
                Game->EntitySetAsDrawable(Me, false);
                CScriptGameResourceObjectMovieBase movie;
                Game->StartMovieSequence("", movie);
                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                RunCutsceneMacro("CS_ARENA_WHISPER_KILLED", mymap, 0, 0, false, true);
                Game->GiveHeroGold(10000);
                Game->GiveHeroMorality(pGlobalScriptDef->ArenaKillWhisperMorality);
            }
            Game->EntityTeleportToThing(Game->GetHero(), Game->GetThingWithScriptName("ArenaCellEntrance2"), false);
            GetMasterData()->WhisperKilledByHero = true;
            Game->RemoveThing(Me, false, true);
        }
    }
    WA_T;
}

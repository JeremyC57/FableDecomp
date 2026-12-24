// NScript::CQ_ArenaScript::CWhisperAlly::Main() -- Whisper beside the hero in the arena: waits out the cut scene that needs her, follows the hero between waves
//   (answers a talk with the fight chat, heals off and re-allies after a hero hit), picks the nearest arena enemy each wave (in round 7 the summoned
//   creature first) with the winning / been-hit / hit chatter on a ten second timer; once FinalBattleCS is set she turns on the hero, fights down to
//   a quarter of her health with the quarter / half / fighting lines, yields in CS_ARENA_WHISPER_BEFORESTRIKE, pleads every ten seconds, and when
//   the hero hits her again speaks her final line, fights to one health and dies in CS_ARENA_WHISPER_KILLED (10000 gold, ArenaKillWhisperMorality,
//   WhisperKilledByHero)
// Leaf: ?Main@CWhisperAlly@CQ_ArenaScript@NScript@@EAEXXZ
// Identity: Ego_r.pdb register_scripts.obj 0x00CF7310 + FableWin.pdb 0x0366A860 ?Main@CWhisperAlly@CQ_ArenaScript@NScript@@EAEXXZ (private virtual);
//   retail entity vtable 0x012F9D10 slot 1 (0x012F9D14) = 0x00F22D80, its only .rdata reference.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F22D80, 10936 bytes incl. the jump table at 0x00F25824 (the plead number 0..4); no EH frame.
// Callees: CEntityScriptBase::IsActiveThreadTerminating 0x00F35B30; ScriptedThingBase ctor 0x007E72A0, IsValid 0x00CD23B9, Release 0x00CD2770,
//   MoveToPosition 0x007E72F0, ClearCommands 0x007E7360, Speak 0x007E7390, IsPerformingScriptTask 0x007E7450, GetScriptThing 0x007E7490, dtor
//   0x007E74D0; rand 0x00BFEB16 (MSVCR71 import thunk) and _ftol2 0x00BFEA70; IsDistanceBetweenThingsUnder 0x00CBE2FF and RunCutsceneMacro
//   0x00CBFB7D (__fastcall); MovieBase ctor 0x006E7B60 / dtor 0x006E7B80; CWideScreenMagicPauseEntities 0x00CBE09A (dtor expanded:
//   PauseAllNonScriptedEntities); cast map ctor 0x00CDBF70 / operator[] 0x00CD3D2E / ~ 0x00CDBFB0, STB operator= 0x008ABD10; CScriptThing
//   operator= 0x008AB980, IsAlive 0x004AB130 (the summoned creature; the enemy's first query expanded, IsDead expanded to the slot 75 call),
//   ~ 0x004AA840; CTimer ctor 0x00CD4450 (the plead timer; the two earlier ones expanded) / ~ 0x00CD4470 (the cold exits); the Me message queries
//   are CScriptThing slots 21 MsgIsHitBy, 27 MsgIsTalkedToBy, 41 MsgIsHitBySpecialAbilityFrom, 42 MsgIsHitByAnySpecialAbilityFrom and
//   46 MsgHitEnemyWithMeleeWeapon; pGlobalScriptDef 0x0143E90C, pDSTGame 0x0143E8F8.
// Layout: engine/CQ_ArenaScript.h (CWhisperAlly: ParentClass +0x14, PMasterData +0x18; CQ_ArenaScript: ArenaState +0xA4, ArenaRound +0xA8,
//   TotalCreatures +0xD0, FinalBattleCS +0x104, WhisperNeededForCutscene +0x115), CQ_SunnyvaleMasterData::WhisperKilledByHero +0x74,
//   CScriptDef::ArenaKillWhisperMorality +0xAF0. Constants: 10.0f 0x01237F0C, 0.25f 0x0123078C, 1.0f 0x0122DED8, 0.0f 0x0122DEDC.
// Shape: read from the FableWin Debug donor. The creature count loop is the generated `if (false) {} else for` (donor 0x0366ABD6, 0x0366ACFD and
//   0x0366D41C: `xor eax,eax; je` round the for) and so is the plead loop (donor 0x0366E9D9: `xor ecx,ecx; je` round a for(;;) whose exit runs
//   the trailing terminate check); the waits are the generated `while (!(cond)) { NewScriptFrame(); T; } T;`. The health bar loop has no trailing
//   check in the donor either. The door thing is a named local in its own scope (its destructor runs before the plead timer is registered).
// Locals: FableWin BPREL records not read; names are descriptive (AttackingArenaEnemy, SpeechTimer, TotalCreatures, enemy, summoned, HealthBar,
//   MaxHealth, SaidQuarter, SaidHalf, YieldHealth, FinalBattleTimer, Pleading, PleadTimer, PleadNumber, InfoBar, seh_me, seh_hero, seh_whisper,
//   mymap, movie, speech_movie, gate, conversation). `Pleading` is set and never read (donor [ebp-0x19] = 1; retail drops it).
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_ASSIGNMENT
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                    // 0x00CD344A
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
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
inline NScript::CQ_SunnyvaleMasterData* NScript::CQ_ArenaScript::CWhisperAlly::GetMasterData() { return PMasterData; }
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
    long YieldHealth = (long)(Game->GetHealth(Me) * 0.25f);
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
    {
        CScriptThing gate = Game->GetThingWithScriptName("ArenaHeroGate");
        Game->OpenDoor(gate);
    }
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

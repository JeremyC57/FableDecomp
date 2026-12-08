// NScript::CQ_OrchardFarmRaidScript::ProcessGameRulesGood() -- the good side of the Orchard Farm raid (twin of ProcessGameRulesEvil
// 0x00DD03D0): wait for the introduction, show the crate counter; each frame update it with the crates left, fail the mission (reason 2)
// when no crate is left before Whisper came and (reason 1) when the hero dies; after the third bandit wave, spawn Whisper at the bandit
// team's spawn point, set the objective, play CS_ORCHARD_GOOD_WHISPER_FRONT / _BACK and show the flourish tutorial once. A failure
// replaces the quest cards and fails the active quest with its reason; success gives the Whisper experience, plays CS_ORCHARD_GOOD_OUTRO,
// adds log-book story entry 80, gives the good completion morality, records OFBR_NoCratesWereStolen (if no crate was stolen) and the
// completion (2), re-enables the farmhouse door, completes both quests and idles until the thread ends.
// Leaf: ?ProcessGameRulesGood@CQ_OrchardFarmRaidScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DD0F60, 2905 bytes, thiscall, plain `ret`, no EH frame; ebx = 0 throughout.
// Identity: Ego_r.pdb + FableWin.pdb ?ProcessGameRulesGood@CQ_OrchardFarmRaidScript@NScript@@QAEXXZ (engine/CQ_OrchardFarmRaidScript.h).
// Callees: as ProcessGameRulesEvil 0x00DD03D0, plus (the outro, out of line here) CScriptGameResourceObjectScriptedThingBase()
//   0x007E72A0 and CScriptGameResourceObjectMovieBase() 0x006E7B60 / ~CScriptGameResourceObjectMovieBase 0x006E7B80; interface slot
//   41/70/72/... as there; CScriptThing slots 6 GetPos and 18 MsgIsKilledBy.
// Layout: engine/CQ_OrchardFarmRaidScript.h: CrateCount +0x48, DoneIntroduction +0x50, WhisperSpawned +0x52, MissionSucceeded +0x60,
//   MissionFailed +0x64, FailReasons +0x68, BanditWavesSpawned +0x7C, ShownCombatFlourishTutorial +0x8A, WhisperInCutscene +0x8B;
//   MasterScriptData +0x44 (CQ_SunnyvaleMasterData OrchardFarmRaidLastCompleted +0x58, OFBRCratesStolen +0x109,
//   OFBR_NoCratesWereStolen +0x10A); pGlobalScriptDef (CScriptDef ExperienceForDefeatingWhisperInOrchardFarm +0xD68,
//   OFGoodCompletionMorality +0xD9C).
// Shape: b1's (0x00DD03D0) prologue, FOR-form endless loop and cut-scene blocks, first try EQ. Retail checks CrateCount == 0 a second
//   time after the whisper block with only the terminate check in it (0x00DD15D9; no store), written as such; the hero-death check
//   follows both crate checks (twice, as retail calls MsgIsKilledBy twice per frame). In this larger function VC7.1 keeps the outro's
//   scripted-thing / movie ctors and the movie dtor out of line (retail 0x00DD17E5 / 0x00DD1893 / 0x00DD190F), with no device.
// Copies: none NEQ (pk_all 16 EQ, pickany_vs_retail 0 NEQ). Unlike b1 this row needs no declared-only ~CCountedPointer<MovieBase>:
//   without it the emitted ~CScriptGameResourceObjectMovieBase copy is EQ to 0x006E7B80 and the leaf stays EQ (with it, the leaf is
//   also EQ but that copy is b1's NEQ 25-byte one). Opt-ins as b1 (existing macros, per TU).
// Local names are descriptive (crateCounter, whisper, backMarker, frontMarker, seh_hero, seh_whisper, cast, movie); PauseMyEntitiesPlease
//   is the landed cut-scene macro's (0x00D647F0).
#include "fable_compiler.h"
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY   // retail calls the cast map's operator[] COMDAT 0x00CD3D2E
#define FABLE_RETAIL_SCRIPT_GETDISTANCEBETWEENTHINGS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "stlport/fable_map.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_OrchardFarmRaidScript.h"
#include "engine/CBaseObject.h"
#include "engine/CScriptGameResourceObjectBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_def_global.h"
#include "engine/fable_script_distance.h"
#include "engine/fable_script_cutscene.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST = 0, SCRIPT_AI_PRIORITY_LOW = 1, SCRIPT_AI_PRIORITY_MEDIUM = 2,
                         SCRIPT_AI_PRIORITY_HIGH = 3, SCRIPT_AI_PRIORITY_HIGHEST = 4 };
inline CScriptThing::~CScriptThing() { }
template<> std::map<CCharString,CScriptGameResourceObjectScriptedThingBase>::map();    // 0x00CDBF70
void FABLE_FASTCALL AddLogbookStoryEntry(long entry);   // 0x00CBE87F

void NScript::CQ_OrchardFarmRaidScript::ProcessGameRulesGood()
{
    while (!DoneIntroduction) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
    }
    if (IsActiveThreadTerminating()) return;
    Game->DisplayQuestInfo(true);
    long crateCounter = Game->AddQuestInfoCounter("HUD_QUEST_ICON_SMALL_CRATE", 3, 1.0f);
    if (false) {} else for (;; Game->NewScriptFrame()) {
        if (IsActiveThreadTerminating()) return;
        Game->UpdateQuestInfoCounter(crateCounter, CrateCount, -1);
        if (CrateCount == 0 && !WhisperSpawned) {
            if (IsActiveThreadTerminating()) return;
            MissionFailed = 2;
        }
        if (Game->GetHero().MsgIsKilledBy("")) {
            if (IsActiveThreadTerminating()) return;
            MissionFailed = 1;
        }
        if (BanditWavesSpawned > 2 && !WhisperSpawned) {
            if (IsActiveThreadTerminating()) return;
            WhisperSpawned = true;
            WhisperInCutscene = true;
            Game->SetQuestCardObjective("Q_OrchardFarmRaidGood", "TEXT_QUEST_PROTECT_FARM_OBJECTIVE_02", "", "Greatwood");
            Game->RemoveQuestInfoElement(crateCounter);
            CScriptThing whisper = Game->CreateCreature("CREATURE_RIVAL_HERO_WHISPER_ORCHARD_FARM", Game->GetThingWithScriptName("BanditTeamSpawn").GetPos(), "OrchardFarmWhisper", false);
            Game->EntityAttachToScript(whisper, "Q_OrchardFarmRaid");
            Game->MiniMapAddMarker(whisper, "HUD_ORB_RED_SMALL");
            CScriptThing backMarker = Game->GetThingWithScriptName("MK_OFWB_WHISPER");
            CScriptThing frontMarker = Game->GetThingWithScriptName("MK_OFWF_WHISPER");
            CScriptGameResourceObjectScriptedThingBase seh_hero;
            CScriptGameResourceObjectScriptedThingBase seh_whisper;
            Game->StartScriptingEntity(whisper, seh_whisper, SCRIPT_AI_PRIORITY_HIGHEST);
            Game->StartScriptingEntity(Game->GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST);
            std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
            cast["HERO"] = seh_hero;
            cast["WHISPER"] = seh_whisper;
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
            Game->FixMovieSequenceCamera(true);
            if (GetDistanceBetweenThings(frontMarker, Game->GetHero()) > GetDistanceBetweenThings(backMarker, Game->GetHero())) {
                if (IsActiveThreadTerminating()) return;
                RunCutsceneMacro("CS_ORCHARD_GOOD_WHISPER_FRONT", cast, 0, 0, false, true);
            } else {
                if (IsActiveThreadTerminating()) return;
                RunCutsceneMacro("CS_ORCHARD_GOOD_WHISPER_BACK", cast, 0, 0, false, true);
            }
            Game->FixMovieSequenceCamera(false);
            if (!ShownCombatFlourishTutorial) {
                if (IsActiveThreadTerminating()) return;
                if (Game->DisplayTutorial((ETutorialCategory)18)) {
                    if (IsActiveThreadTerminating()) return;
                    while (!Game->MsgIsTutorialClickedPast()) {
                        Game->NewScriptFrame();
                        if (IsActiveThreadTerminating()) return;
                    }
                    if (IsActiveThreadTerminating()) return;
                }
                ShownCombatFlourishTutorial = true;
            }
            WhisperInCutscene = false;
        }
        if (CrateCount == 0) {
            if (IsActiveThreadTerminating()) return;
        }
        if (Game->GetHero().MsgIsKilledBy("")) {
            if (IsActiveThreadTerminating()) return;
            MissionFailed = 1;
        }
        if (MissionSucceeded) {
            if (IsActiveThreadTerminating()) return;
            Game->GiveHeroExperience(pGlobalScriptDef->ExperienceForDefeatingWhisperInOrchardFarm);
            CScriptThing whisper = Game->GetThingWithScriptName("OrchardFarmWhisper");
            CScriptGameResourceObjectScriptedThingBase seh_hero;
            CScriptGameResourceObjectScriptedThingBase seh_whisper;
            Game->StartScriptingEntity(Game->GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST);
            Game->StartScriptingEntity(whisper, seh_whisper, SCRIPT_AI_PRIORITY_HIGHEST);
            {
                std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
                cast["HERO"] = seh_hero;
                cast["WHISPER"] = seh_whisper;
                CScriptGameResourceObjectMovieBase movie;
                Game->StartMovieSequence("", movie);
                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                RunCutsceneMacro("CS_ORCHARD_GOOD_OUTRO", cast, 0, 0, false, true);
            }
            AddLogbookStoryEntry(80);
            Game->GiveHeroMorality(pGlobalScriptDef->OFGoodCompletionMorality);
            if (!MasterScriptData->OFBRCratesStolen) {
                if (IsActiveThreadTerminating()) return;
                MasterScriptData->OFBR_NoCratesWereStolen = true;
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) return;
            }
            MasterScriptData->OrchardFarmRaidLastCompleted = 2;
            Game->RemoveQuestInfoElement(crateCounter);
            Game->SetThingAsUsable(Game->GetThingWithScriptName("OFFarmhouseDoor"), true);
            Game->SetQuestAsCompleted(Game->GetActiveQuestName(), false, false, false);
            Game->SetQuestAsCompleted("Q_OrchardFarmRaidGood", true, false, false);
            Game->DeactivateQuestLater("Q_OrchardFarmRaidGood", 0);
            Game->DeactivateQuestLater("Q_OrchardFarmRaid", 0);
            for (;;) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) return;
            }
        }
        if (MissionFailed != 0) {
            if (IsActiveThreadTerminating()) return;
            ReplaceQuestCards();
            Game->RemoveQuestInfoElement(crateCounter);
            Game->SetQuestAsFailed(Game->GetActiveQuestName(), true, FailReasons[MissionFailed], true);
            Game->DeactivateQuestLater("Q_OrchardFarmRaidGood", 0);
            Game->DeactivateQuestLater("Q_OrchardFarmRaid", 0);
        }
    }
}
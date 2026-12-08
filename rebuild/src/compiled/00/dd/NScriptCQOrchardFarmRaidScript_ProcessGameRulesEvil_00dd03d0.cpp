// NScript::CQ_OrchardFarmRaidScript::ProcessGameRulesEvil() -- the evil side of the Orchard Farm raid: wait for the introduction, show the
// crate counter (3 crates); each frame update it, and once no crate is left and Whisper has not come yet, spawn her at the guard team's
// spawn point, set the quest card objective, script her and the hero and play CS_ORCHARD_EVIL_WHISPER_FRONT (the hero farther from
// MK_OFWF_WHISPER than from MK_OFWB_WHISPER) or _BACK, then show the flourish tutorial once. The hero's death fails the mission; a failure (MissionFailed)
// replaces the quest cards and fails the active quest with its reason; success (MissionSucceeded) gives the Whisper experience, plays
// CS_ORCHARD_EVIL_OUTRO, adds log-book story entry 85, gives the evil completion morality, records the completion in the master data,
// re-enables the farmhouse door, completes both quests and idles until the thread ends.
// Leaf: ?ProcessGameRulesEvil@CQ_OrchardFarmRaidScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DD03D0, 2777 bytes, thiscall, plain `ret`, no EH frame; ebx = 0 throughout.
// Identity: Ego_r.pdb + FableWin.pdb ?ProcessGameRulesEvil@CQ_OrchardFarmRaidScript@NScript@@QAEXXZ (declared in
//   engine/CQ_OrchardFarmRaidScript.h); bound at 0x00DD03D0 (self_symbols; the class Main 0x00DCC770 spawns it as a thread).
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CScriptBase::IsActiveThreadTerminating 0x00CB7940,
//   ReplaceQuestCards 0x00DD0EB0, GetDistanceBetweenThings 0x00CBE512 / RunCutsceneMacro 0x00CBFB7D / AddLogbookStoryEntry 0x00CBE87F
//   (__fastcall), ~CScriptThing 0x004AA840, CBaseObject() 0x0099A380 / ~CBaseObject 0x0099A430 (the expanded scripted-thing and movie
//   ctors, the expanded outro movie dtor), ~CScriptGameResourceObjectScriptedThingBase 0x007E74D0, its operator= 0x008ABD10, the cast
//   map's ctor 0x00CDBF70 / dtor 0x00CDBFB0 / operator[] 0x00CD3D2E, ~CScriptGameResourceObjectMovieBase 0x006E7B80 (the whisper
//   cut-scene's exits), CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer 0x006E7AB0; through the interface (+0x40)
//   NewScriptFrame (7), StartScriptingEntity (8), MsgIsTutorialClickedPast (41), GetHero (70), GetThingWithScriptName (72),
//   CreateCreature (91), DisplayTutorial (118), GiveHeroExperience (128), GiveHeroMorality (156), DeactivateQuestLater (281),
//   SetQuestAsCompleted (288), SetQuestAsFailed (289), SetQuestCardObjective (296), DisplayQuestInfo (321), AddQuestInfoCounter (327),
//   UpdateQuestInfoCounter (335), RemoveQuestInfoElement (338), MiniMapAddMarker (350), StartMovieSequence (370),
//   FixMovieSequenceCamera (371), PauseAllNonScriptedEntities (379, through the inline CWideScreenMagicPauseEntities), SetThingAsUsable
//   (447), EntityAttachToScript (465), GetActiveQuestName (655); CScriptThing slots 6 GetPos and 18 MsgIsKilledBy (the hero).
// Layout: engine/CQ_OrchardFarmRaidScript.h: CrateCount +0x48, DoneIntroduction +0x50, WhisperSpawned +0x52, MissionSucceeded +0x60,
//   MissionFailed +0x64, FailReasons +0x68, ShownCombatFlourishTutorial +0x8A, WhisperInCutscene +0x8B; MasterScriptData +0x44
//   (CQ_SunnyvaleMasterData::OrchardFarmRaidLastCompleted +0x58); pGlobalScriptDef 0x0143E90C (CScriptDef
//   ExperienceForDefeatingWhisperInOrchardFarm +0xD68, OFEvilCompletionMorality +0xD98).
// Shape: the generated-script endless loop `for (;; Game->NewScriptFrame())` with the terminate check at its head (retail checks once
//   before the loop and after each NewScriptFrame), written in the generated FOR form `if (false) {} else for (...)` (landed 0x00D20A40,
//   0x00CFF110): with a plain `for` VC7.1 expands ~CScriptGameResourceObjectMovieBase at the whisper cut-scene's normal exit (2793 v
//   2777); retail calls it there and expands it only in the outro. A plain `for (;;)` with the checks written before the loop and at
//   its foot leaves both outro scripted-thing ctors and the outro movie ctor / dtor out of line (2729). The cut-scene blocks are the
//   landed sibling DoCutsceneIfRequired 0x00DCFA60's (cast map, movie, CWideScreenMagicPauseEntities: the terminate exits inside the
//   whisper cut-scene go through its inline dtor, retail's pads 0x00DD0B11 / 0x00DD0B1F), the map ctor declared only and ~map through
//   FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY (retail calls 0x00CDBF70 / 0x00CDBFB0). Probes: probes/RESULTS.tsv.
// Pick-any (EXTRA_RULES 2026-11-24): one copy this object emits differs from retail, the leaf-referenced
//   ??1CScriptGameResourceObjectMovieBase@@UAE@XZ (25 v 66 at 0x006E7B80; the whisper cut-scene's exits call it). It is bound at HEAD and
//   object-identical (bytes, relocation symbols, COMDAT select-any) to the landed HEAD copies of 0x00D321C0 / 0x00D32630 / 0x00D62480 /
//   0x00D6D670 / 0x00D8BCD0 (symeq 7e8ec4a9cd4b; T3 nf340; first use of the rule 0x00ED8680, same copy). Every copy-EQ / copy-free text
//   moves this leaf (v 2777): FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR 2761, the declared-only
//   ~CCountedPointer<MovieBase> dropped 2761, NF343's M (the declaration made inline + the ~CCountedPointer<MovieBase> body at row end)
//   2761. Debt, booked.
// Opt-ins (existing, per TU): FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA and FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY (as landed 0x00D32630 /
//   0x00DC0FF0: the ReleaseData<STB> copy EQ, _M_erase 0x00CD344A out of line, no NEQ _M_erase / ~pair copy); FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
//   with FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY (fable_map.h NF178b: a cast-map row whose leaf calls ~map 0x00CDBFB0 and expands no
//   ~_Rb_tree: no NEQ _Rb_tree::clear copy). Leaf EQ 2777 with and without all four.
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
template <> CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();   // 0x006E7AB0
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST = 0, SCRIPT_AI_PRIORITY_LOW = 1, SCRIPT_AI_PRIORITY_MEDIUM = 2,
                         SCRIPT_AI_PRIORITY_HIGH = 3, SCRIPT_AI_PRIORITY_HIGHEST = 4 };
inline CScriptThing::~CScriptThing() { }
template<> std::map<CCharString,CScriptGameResourceObjectScriptedThingBase>::map();    // 0x00CDBF70
void FABLE_FASTCALL AddLogbookStoryEntry(long entry);   // 0x00CBE87F

void NScript::CQ_OrchardFarmRaidScript::ProcessGameRulesEvil()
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
        Game->UpdateQuestInfoCounter(crateCounter, 3 - CrateCount, -1);
        if (CrateCount == 0 && !WhisperSpawned) {
            if (IsActiveThreadTerminating()) return;
            WhisperInCutscene = true;
            WhisperSpawned = true;
            Game->SetQuestCardObjective("Q_OrchardFarmRaidEvil", "TEXT_QUEST_PROTECT_FARM_EVIL_OBJECTIVE_02", "", "Greatwood");
            CScriptThing whisper = Game->CreateCreature("CREATURE_RIVAL_HERO_WHISPER_ORCHARD_FARM", Game->GetThingWithScriptName("GuardTeamSpawn").GetPos(), "OrchardFarmWhisper", false);
            Game->RemoveQuestInfoElement(crateCounter);
            Game->MiniMapAddMarker(whisper, "HUD_ORB_RED_SMALL");
            Game->EntityAttachToScript(whisper, "Q_OrchardFarmRaid");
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
                RunCutsceneMacro("CS_ORCHARD_EVIL_WHISPER_FRONT", cast, 0, 0, false, true);
            } else {
                if (IsActiveThreadTerminating()) return;
                RunCutsceneMacro("CS_ORCHARD_EVIL_WHISPER_BACK", cast, 0, 0, false, true);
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
                RunCutsceneMacro("CS_ORCHARD_EVIL_OUTRO", cast, 0, 0, false, true);
            }
            AddLogbookStoryEntry(85);
            Game->GiveHeroMorality(pGlobalScriptDef->OFEvilCompletionMorality);
            MasterScriptData->OrchardFarmRaidLastCompleted = 1;
            Game->RemoveQuestInfoElement(crateCounter);
            Game->SetThingAsUsable(Game->GetThingWithScriptName("OFFarmhouseDoor"), true);
            Game->SetQuestAsCompleted(Game->GetActiveQuestName(), false, false, false);
            Game->SetQuestAsCompleted("Q_OrchardFarmRaidEvil", true, false, false);
            Game->DeactivateQuestLater("Q_OrchardFarmRaidEvil", 0);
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
            Game->DeactivateQuestLater("Q_OrchardFarmRaidEvil", 0);
            Game->DeactivateQuestLater("Q_OrchardFarmRaid", 0);
        }
    }
}
// NScript::CQ_TraderEscortScript::WatchForMissionRules() -- the Darkwood trader escort quest's rules thread. Before the intro: wait for
// Darkwood1, script the hero and the two intro traders (nearest DarkwoodTrader to MK_DTE_INTRO_TRADER1, and the next one) into a cast
// map and play CS_DARKWOOD_TRADER_INTRO. Set objective 02, show the quest start screen and the follow / wait info (Xbox or PC text) once,
// wait for a living trader, then each frame: the gone-wrong-way info in GreatwoodCaves, the CS_DARKWOOD_TRADER_BALVERINE cut-scene in
// Darkwood2, the end check in BarrowFields (no EndTrader alive: wait at M_EndTheQuestHere within 4 units with every living trader),
// success (gold per trader, quest completed, creature generators back on, deactivate once BarrowFields unloads), failure when no
// trader is left (generators on, TEXT_QST_067_QUEST_FAILED_TRADERS_DIED), and an autosave on reaching Darkwood4 / Darkwood6.
// Leaf: ?WatchForMissionRules@CQ_TraderEscortScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E06440, 4596 bytes, thiscall, plain `ret` (two epilogues), no EH frame, frame 0xF4.
// Identity: Ego_r.pdb + FableWin.pdb ?WatchForMissionRules@CQ_TraderEscortScript@NScript@@QAEXXZ (declared in engine/CQ_TraderEscortScript.h).
// Callees: CCharString 0x0099E4B0 / 0x0099EBF0 / 0x0099EAE0, CWideString 0x0099B6B0 / 0x0099B510, IsActiveThreadTerminating 0x00CB7940,
//   IsDistanceBetweenThingsUnder 0x00CBE2FF, RunCutsceneMacro 0x00CBFB7D, map ctor 0x00CDBF70 / dtor 0x00CDBFB0 / operator[] 0x00CD3D2E,
//   ScriptedThingBase operator= 0x008ABD10 / dtor 0x007E74D0, MovieBase ctor 0x006E7B60 / dtor 0x006E7B80 (called in the loop's
//   cut-scene; expanded in the intro, calling ~CCountedPointer<MovieBase> 0x006E7AB0), CScriptThing operator= 0x008AB980 / dtor
//   0x004AA840 / IsAlive 0x004AB130 (also through the vptr), vector<CScriptThing> dtor 0x008AC970, CBaseObject 0x0099A380 / 0x0099A430,
//   CBaseClass 0x0099A2D0, Compare 0x00411570; the interface through Game (+0x40).
// Layout: engine/CQ_TraderEscortScript.h (PDB, retail base 0x14 smaller): TradersStillAliveCounter +0x50, IntroFinished +0x56,
//   FollowInfoGiven +0x57, EndStarted +0x58, SavedInMiddle +0x59, SavedNearEnd +0x5A, MissionFailed +0x6D, QuestStartScreened +0x6E,
//   GoneWrongWay +0x6F, ShownBalverine +0x70; engine/CScriptDef.h TE_TraderGoldReward +0xE24 (pGlobalScriptDef 0x0143E90C).
// Shape: generated-script form (a terminate check before each statement). Cut-scene blocks: movie local, StartMovieSequence, a
//   CWideScreenMagicPauseEntities (PauseAllNonScriptedEntities true / false round the macro, as the same-TU CDarkwoodTrader::Main
//   0x00E07640). The main loop is in the generated FOR form `if (false) {} else for (;;)` (GOTCHAS, T1B8): a plain for(;;) expands the
//   Balverine cut-scene's movie ctor and dtor (4642 v 4596; retail calls 0x006E7B60 / 0x006E7B80 there). ~CCountedPointer<MovieBase> is declared only (FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50),
//   as retail calls 0x006E7AB0 inside the expanded movie dtor; with the generic inline body the intro's movie dtor is called (4580 v 4596).
// Inferred (DEBT): the BarrowFields wait-loop test `!= false` (retail `test al,al ; setne bl`; the plain call gives `mov bl,al`), and the
//   end check `if (!end_trader.IsAlive() && !EndStarted)` (retail tests EndStarted after the IsAlive call and threads it to the success block).
// Pick-any: this object emits ??1CScriptGameResourceObjectMovieBase@@UAE@XZ (25 bytes, call form, leaf-referenced: the Balverine
//   cut-scene calls it), which differs from retail 0x006E7B80 (66) and is object-identical (symeq 7e8ec4a9cd4b) to the landed copies of
//   0x00D321C0 / 0x00D32630 / 0x00D62480 / 0x00D6D670 / 0x00D8BCD0 (EXTRA_RULES 2026-11-24; T3_PROPOSED). Copy-EQ / copy-free texts move the
//   leaf: generic ~CCountedPointer<MovieBase> 4580, MOVIEBASE_OUTOFLINE_DTOR 4580, both 4580.
// CScriptThing: the implicit-body ctor / dtor are defined inline here (the dtor is still called out of line at every site), so the
//   object's ??_GCScriptThing copy is the landed emitters' 87-byte form (pick-any EQ; a declared-only dtor gives a 30-byte NEQ copy).
// Existing per-TU opt-ins (no header change), as landed 0x00D32630 / 0x00DC0FF0 / 0x00DD03D0: FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA,
//   FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY, FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY, FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY (retail calls the
//   cast map's dtor 0x00CDBFB0); they leave the leaf EQ and take the object from 5 NEQ pick-any copies to 2 (~MovieBase above, and
//   ??8?$CBasicString@D 0x004115A0, 20 v 88, not leaf-referenced, identical to the same-TU landed 0x00E07640's copy: debt, T3_PROPOSED).
#include "fable_compiler.h"
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_INLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CQ_TraderEscortScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/fable_script_distance.h"
#include "stlport/fable_map.h"
#include "engine/fable_script_cutscene.h"        // RunCutsceneMacro 0x00CBFB7D
#include "engine/fable_script_def_global.h"     // pGlobalScriptDef 0x0143E90C
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST=0, SCRIPT_AI_PRIORITY_LOW=1, SCRIPT_AI_PRIORITY_MEDIUM=2, SCRIPT_AI_PRIORITY_HIGH=3, SCRIPT_AI_PRIORITY_HIGHEST=4 };
inline CScriptThing::CScriptThing() { }
inline CScriptThing::~CScriptThing() { }
#define TE_T if (IsActiveThreadTerminating()) return

void NScript::CQ_TraderEscortScript::WatchForMissionRules()
{
    CCharString region;
    if (!IntroFinished) {
        TE_T;
        SavedInMiddle = false;
        while (!Game->IsRegionLoaded("Darkwood1")) {
            Game->NewScriptFrame();
            TE_T;
        }
        TE_T;
        CScriptThing trader1 = Game->GetNearestWithScriptName(Game->GetThingWithScriptName("MK_DTE_INTRO_TRADER1"), "DarkwoodTrader");
        CScriptThing trader2 = Game->GetNearestWithScriptName(trader1, "DarkwoodTrader");
        CScriptGameResourceObjectScriptedThingBase seh_trader1;
        CScriptGameResourceObjectScriptedThingBase seh_trader2;
        CScriptGameResourceObjectScriptedThingBase seh_hero;
        Game->StartScriptingEntity(Game->GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST);
        Game->StartScriptingEntity(trader1, seh_trader1, SCRIPT_AI_PRIORITY_HIGHEST);
        Game->StartScriptingEntity(trader2, seh_trader2, SCRIPT_AI_PRIORITY_HIGHEST);
        std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> mymap;
        mymap["HERO"] = seh_hero;
        mymap["TRADER1"] = seh_trader1;
        mymap["TRADER2"] = seh_trader2;
        CScriptGameResourceObjectMovieBase movie;
        Game->StartMovieSequence("", movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
        Game->FixMovieSequenceCamera(true);
        RunCutsceneMacro("CS_DARKWOOD_TRADER_INTRO", mymap, 0, 0, false, true);
        Game->FixMovieSequenceCamera(false);
    }
    Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_DARKWOOD_TRADER_ESCORT_OBJECTIVE_02", "Darkwood4", "Greatwood");
    if (!QuestStartScreened) {
        TE_T;
        IntroFinished = true;
        Game->KickOffQuestStartScreen(Game->GetActiveQuestName(), true, false);
        QuestStartScreened = true;
    }
    if (!FollowInfoGiven) {
        TE_T;
        if (Game->IsXbox()) {
            TE_T;
            Game->DisplayGameInfo("TEXT_QST_067_INFO_USING_FOLLOW_WAIT");
            while (!Game->MsgIsGameInfoClickedPast()) {
                Game->NewScriptFrame();
                TE_T;
            }
            TE_T;
        } else {
            TE_T;
            Game->DisplayGameInfo("TEXT_QST_067_INFO_USING_FOLLOW_WAIT_PC");
            while (!Game->MsgIsGameInfoClickedPast()) {
                Game->NewScriptFrame();
                TE_T;
            }
            TE_T;
        }
        FollowInfoGiven = true;
    }
    while (TradersStillAliveCounter <= 0) {
        Game->NewScriptFrame();
        TE_T;
    }
    TE_T;
    CScriptThing end_marker;
    CScriptThing end_trader;
    if (SavedInMiddle) {
        TE_T;
        Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_DARKWOOD_TRADER_ESCORT_OBJECTIVE_03", "BarrowFields", "BarrowFields");
    }
    TE_T;
    if (false) {} else for (;;) {
        if (!GoneWrongWay && Game->IsRegionLoaded("GreatwoodCaves")) {
            TE_T;
            Game->DisplayGameInfo("TEXT_QST_067_INFO_GONE_WRONG_WAY");
            while (!Game->MsgIsGameInfoClickedPast()) {
                Game->NewScriptFrame();
                TE_T;
            }
            TE_T;
            GoneWrongWay = true;
        }
        if (!ShownBalverine && Game->IsRegionLoaded("Darkwood2")) {
            TE_T;
            std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> mymap;
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
            RunCutsceneMacro("CS_DARKWOOD_TRADER_BALVERINE", mymap, 0, 0, false, true);
            ShownBalverine = true;
        }
        if (!EndStarted && Game->IsRegionLoaded("BarrowFields") && !reinterpret_cast<const CScriptThing&>(end_trader).IsAlive()) {
            TE_T;
            end_trader = Game->GetThingWithScriptName("EndTrader");
            end_marker = Game->GetThingWithScriptName("M_EndTheQuestHere");
            if (!reinterpret_cast<const CScriptThing&>(end_trader).IsAlive() && !EndStarted) {
                TE_T;
                while (!EndStarted && Game->IsRegionLoaded("BarrowFields")) {
                    Game->NewScriptFrame();
                    TE_T;
                    if (IsDistanceBetweenThingsUnder(Game->GetHero(), end_marker, 4.0f)) {
                        TE_T;
                        std::vector<CScriptThing> traders;
                        Game->GetAllThingsWithScriptName("DarkwoodTrader", traders);
                        if (traders.size() == TradersStillAliveCounter) {
                            TE_T;
                            EndStarted = true;
                        }
                    }
                }
                TE_T;
            }
        }
        if (EndStarted) {
            TE_T;
            std::vector<CScriptThing> traders;
            Game->GetAllThingsWithScriptName("DarkwoodTrader", traders);
            Game->GiveHeroGold(traders.size() * pGlobalScriptDef->TE_TraderGoldReward);
            Game->SetQuestAsCompleted(Game->GetActiveQuestName(), true, false, false);
            Game->SetCreatureGeneratorsEnabled("Darkwood1", true);
            Game->SetCreatureGeneratorsEnabled("Darkwood2", true);
            Game->SetCreatureGeneratorsEnabled("Darkwood3", true);
            Game->SetCreatureGeneratorsEnabled("Darkwood5", true);
            Game->SetCreatureGeneratorsEnabled("Darkwood6", true);
            while (Game->IsRegionLoaded("BarrowFields") != false) {
                Game->NewScriptFrame();
                TE_T;
            }
            TE_T;
            Game->DeactivateQuestLater(Game->GetActiveQuestName(), 0);
            for (;;) {
                Game->NewScriptFrame();
                TE_T;
            }
        }
        if (TradersStillAliveCounter == 0) {
            TE_T;
            Game->SetCreatureGeneratorsEnabled("Darkwood1", true);
            Game->SetCreatureGeneratorsEnabled("Darkwood2", true);
            Game->SetCreatureGeneratorsEnabled("Darkwood3", true);
            Game->SetCreatureGeneratorsEnabled("Darkwood5", true);
            Game->SetCreatureGeneratorsEnabled("Darkwood6", true);
            Game->SetQuestAsFailed(Game->GetActiveQuestName(), true, L"TEXT_QST_067_QUEST_FAILED_TRADERS_DIED", true);
            MissionFailed = true;
            CScriptThing trader = Game->GetThingWithScriptName("DarkwoodTrader");
            if (Game->IsRegionLoaded("Darkwood1") && trader.IsAlive()) {
                TE_T;
                while (reinterpret_cast<const CScriptThing&>(trader).IsAlive()) {
                    Game->NewScriptFrame();
                    TE_T;
                }
                TE_T;
            }
            Game->DeactivateQuestLater(Game->GetActiveQuestName(), 0);
        }
        if (!SavedInMiddle && Game->MsgOnRegionLoaded(region) && region == "Darkwood4") {
            TE_T;
            SavedInMiddle = true;
            Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_DARKWOOD_TRADER_ESCORT_OBJECTIVE_03", "BarrowFields", "BarrowFields");
            Game->AutoSaveCheckPoint();
        }
        if (!SavedNearEnd && Game->MsgOnRegionLoaded(region) && region == "Darkwood6") {
            TE_T;
            SavedNearEnd = true;
            Game->AutoSaveCheckPoint();
        }
        Game->NewScriptFrame();
        TE_T;
    }
}
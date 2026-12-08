// NScript::CQ_HangingTreeEvilScript::Introduction() -- the Hanging Tree (evil) intro: collect the HTE_FreedomFighter bandits and take each and the hero under scripted control, cast them as HERO / BAN1..BAN4 and play CS_HANGINGTREE_EVIL_INTRO inside a paused, camera-fixed movie sequence; then three script frames, the quest start screen once, flag IntroCutscenePlayed and wait until the bandits have started
// Revisit: inline-depth -- byte-exact, but reached through the header opt-in FABLE_RETAIL_UISTATE_VECTOR_TRANSFER_PASS31 (#pragma inline_depth(1) inside a FABLE_FORCEINLINE resize(n)), a region retail most likely never wrote; redo pragma-free once the retail mechanism is found (owner 2026-11-02)
// Grade: RELOCATION_MATCH (1516 bytes)
// Shape: retail expands STLport vector<STB>::resize(n) while calling resize(n, x) 0x00CD3CCB and the STB default ctor 0x007E72A0 / dtor 0x007E74D0 for its temporary (the hero handle's are expanded): existing opt-ins FABLE_RETAIL_UISTATE_VECTOR_TRANSFER_PASS31 (FABLE_FORCEINLINE resize(n) with #pragma inline_depth(1) inside) + FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY (resize(n, x) declared only)
// Leaf: ?Introduction@CQ_HangingTreeEvilScript@NScript@@QAEXXZ
// Pick-any: the PASS31 device emits a select-any ?resize@?$vector@VCScriptGameResourceObjectScriptedThingBase@@...@@QAEXI@Z (121 B,
//   referenced only from .debug$F, not by the leaf) that differs from retail 0x00CD3DA4; HEAD binds that symbol to the landed 0x00CD3DA4,
//   now itself a pick-any COMDAT (re-port 2026-12-08), so the two link (link order keeps the first object's body). Debt (2026-11-21 rule).
//   Other unreferenced shared-header NEQ copies, existing debt with the landed cutscene rows: ~MovieBase 0x006E7B80, _Rb_tree::clear
//   0x00CD3699, CCountedPointer<STB>::ReleaseData 0x007E70E0, ~vector<STB> 0x00CD319B.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D6D080, 1516 bytes, thiscall, plain `ret`, no EH frame. Literals "HTE_FreedomFighter"
//   0x012D2050, "HERO" 0x01255174, "BAN1".."BAN4" 0x012D1F04 / 0x012D1EFC / 0x012D1EF4 / 0x012D241C, "" 0x0122D70E,
//   "CS_HANGINGTREE_EVIL_INTRO" 0x012D2400, "Q_HangingTreeEvil" 0x012C4E4C.
// Identity (two sources): Ego_r.pdb / FableWin.pdb name set ?Introduction@CQ_HangingTreeEvilScript@NScript@@QAEXXZ (no other
//   unplaced no-argument member of the class plays the intro cut scene); the only caller is CQ_HangingTreeEvilScript::DoMission
//   0x00D6BFA0 (call at 0x00D6C1F8, right after SpawnParty); the body plays CS_HANGINGTREE_EVIL_INTRO and sets the PDB member
//   IntroCutscenePlayed. Catalog label `_global::CQ_HangingTreeEvil_Init` is a gap-scan placeholder.
// Layout: engine/CQ_HangingTreeEvilScript.h (Game +0x40, IntroCutscenePlayed +0x48, BanditsStarted +0x49,
//   QuestStartScreenShown +0x54); the Introduction declaration is the overlay opt-in FABLE_RETAIL_CQ_HANGINGTREEEVIL_INTRODUCTION.
// Callees: CCharString 0x0099EBF0 / ~ 0x0099EAE0, CBaseObject() 0x0099A380 / operator= 0x0099A3B0 / ~ 0x0099A430,
//   CScriptGameResourceObjectScriptedThingBase() 0x007E72A0 / ~ 0x007E74D0 (resize's default value), vector<STB>::resize
//   0x00CD3CCB, map operator[] 0x00CD3D2E / _M_erase 0x00CD344A, movie PImp dtor 0x006E7AB0, RunCutsceneMacro 0x00CBFB7D,
//   IsActiveThreadTerminating 0x00CB7940, malloc 0x00BFEA0E / free 0x00BFEA14 / operator delete 0x00BFE9BC; CGameScriptInterfaceBase
//   slots 7 NewScriptFrame, 8 StartScriptingEntity, 70 GetHero, 75 GetAllThingsWithScriptName, 309 KickOffQuestStartScreen,
//   370 StartMovieSequence, 371 FixMovieSequenceCamera, 379 PauseAllNonScriptedEntities.
#define FABLE_RETAIL_UISTATE_VECTOR_TRANSFER_PASS31
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CQ_HANGINGTREEEVIL_INTRODUCTION
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
template <> CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();   // 0x006E7AB0
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_HangingTreeEvilScript.h"
#include "engine/fable_script_cutscene.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST=0, SCRIPT_AI_PRIORITY_LOW=1, SCRIPT_AI_PRIORITY_MEDIUM=2, SCRIPT_AI_PRIORITY_HIGH=3, SCRIPT_AI_PRIORITY_HIGHEST=4 };

void NScript::CQ_HangingTreeEvilScript::Introduction()
{
    {
        std::vector<CScriptThing> bandits;
        std::vector<CScriptGameResourceObjectScriptedThingBase> banditHandles;
        Game->GetAllThingsWithScriptName("HTE_FreedomFighter", bandits);
        banditHandles.resize(bandits.size());
        for (unsigned int i = 0; i < bandits.size(); ++i)
            Game->StartScriptingEntity(bandits[i], banditHandles[i], SCRIPT_AI_PRIORITY_HIGHEST);
        CScriptGameResourceObjectScriptedThingBase heroHandle;
        Game->StartScriptingEntity(Game->GetHero(), heroHandle, SCRIPT_AI_PRIORITY_HIGHEST);
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
        cast["HERO"] = heroHandle;
        cast["BAN1"] = banditHandles[0];
        cast["BAN2"] = banditHandles[1];
        cast["BAN3"] = banditHandles[2];
        cast["BAN4"] = banditHandles[3];
        CScriptGameResourceObjectMovieBase movie;
        Game->StartMovieSequence("", movie);
        CWideScreenMagicPauseEntities pause(*Game);
        Game->FixMovieSequenceCamera(true);
        RunCutsceneMacro("CS_HANGINGTREE_EVIL_INTRO", cast, 0, 0, false, true);
        Game->FixMovieSequenceCamera(false);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    if (!QuestStartScreenShown) {
        if (IsActiveThreadTerminating())
            return;
        Game->KickOffQuestStartScreen("Q_HangingTreeEvil", true, false);
        QuestStartScreenShown = true;
    }
    IntroCutscenePlayed = true;
    while (!BanditsStarted) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
}
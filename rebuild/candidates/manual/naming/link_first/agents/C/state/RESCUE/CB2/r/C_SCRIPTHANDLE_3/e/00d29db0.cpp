// NScript::CQ_EndGameScript::CMK_GHC_HERO3::Main() -- Gateway to Hook Coast, hero marker 3: fade in; once, pass the guildmaster's
// Leaf: ?Main@CMK_GHC_HERO3@CQ_EndGameScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
//   "find the abbey" message; unless the abbey cut-scene already played, set the Hook Coast objective, wait until the hero
//   is within 15 of Me, take the hero under scripted control and play CS_GATEWAY_ABBEY in a paused movie sequence; then add
//   log-book story entry 250, mark the cut-scene played, remove Me's mini-map marker and set the next objective
// Retail: Fable.exe @ 0x00D29DB0, 963 bytes (+ int3 padding), plain `ret`.
// Callees: IsActiveThreadTerminating 0x00F35B30, CCharString 0x0099EBF0 / 0x0099EAE0, IsDistanceBetweenThingsUnder
//   0x00CBE2FF (__fastcall), scripted-thing handle ctor 0x007E72A0 / dtor 0x007E74D0 / IsValid 0x00CD23B9 / Release
//   0x00CD2770, CBaseIntelligentPointer ctor 0x0099A380 / operator= 0x0099A3B0 / dtor 0x0099A430, the handle's
//   CCountedPointer operator= 0x008AB1E0, cast map ctor 0x00CDBF70 / dtor 0x00CDBFB0 / operator[] 0x00CD3D2E, movie PImp
//   dtor 0x006E7AB0, RunCutsceneMacro 0x00CBFB7D (__fastcall), AddLogbookStoryEntry 0x00CBE87F (__fastcall); GameCalls
//   slots 7 NewScriptFrame, 8 StartScriptingEntity, 70 GetHero, 274 HeroReceiveMessageFromGuildMaster, 296
//   SetQuestCardObjective, 352 MiniMapRemoveMarker, 370 StartMovieSequence, 374 FadeScreenIn, 379
//   PauseAllNonScriptedEntities, 655 GetActiveQuestName.
// Layout: entity-script base {vptr, Game +4, Me +8}, ParentClass +0x14 (flags +0x50 abbey cut-scene played, +0x53 message
//   given), PMasterData +0x18 (flag +0x60). Handle / map / movie classes as the landed CBowerstoneIntroGuard::Main
//   0x00D246C0, except that this TU calls the handle's ctor and dtor out of line.
// Shape: the movie handle is a destructor-less view destroyed by hand (Bowerstone idiom): retail expands its destructor
//   without the 0x01260EF4 vptr store (PImp dtor 0x006E7AB0, then the base vptr 0x0126008C and 0x0099A430), and VC7.1
//   stores that vptr in a user-written destructor and calls the implicit one out of line here.
// Naming wave 35: identity reg 00d276aa "MK_GHC_HERO3" in 00d27460; Alloc 00d29460; vtable 012cbc90 slot 1; PDB ?Main@CMK_GHC_HERO3@CQ_EndGameScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CMK_GHC_HERO3::Main (wave3/labels_alloc.tsv); PDB ?Main@CMK_GHC_HERO3@CQ_EndGameScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CMK_GHC_HERO3@@QAEXXZ`; this source now defines the PDB member (class model unchanged); same bytes.
// Inline-budget: the small members are expanded at T400, as in the landed 0x00D29880 of the same file; the members with a switch below keep the calls retail has.
// Flags: /d2inlT400
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_EndGameScript.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_cutscene.h"
#include "engine/TRetVoid.h"
void FABLE_FASTCALL AddLogbookStoryEntry(long entry);                                                          // 0x00CBE87F
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF

void NScript::CQ_EndGameScript::CMK_GHC_HERO3::Main()
{
    TRetVoid _Fail_Val;
    Game.FadeScreenIn();
    if (!ParentClass.MotherSpoken) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game.HeroReceiveMessageFromGuildMaster("TEXT_QST_025_MOTHER_FIND_ABBEY_10", "", true, true);
        ParentClass.MotherSpoken = true;
    }
    if (ParentClass.SeenAbbey) return;
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    Game.SetQuestCardObjective(Game.GetActiveQuestName(), "TEXT_QUEST_GATEWAY_TO_HOOK_COAST_OBJECTIVE_02", "HookCoast", "HookCoast");
    while (!IsDistanceBetweenThingsUnder(Me, Game.GetHero(), 15.0f)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    {
        CScriptGameResourceObjectScriptedThingBase seh_hero;
        if (seh_hero.IsValid()) seh_hero.Release();
        while (!Game.StartScriptingEntity(Game.GetHero(), seh_hero, (EScriptAIPriority)4)) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
        mymap["HERO"] = seh_hero;
        {
            CScriptGameResourceObjectMovieBase speech_movie;
            Game.StartMovieSequence("", speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
            RunCutsceneMacro("CS_GATEWAY_ABBEY", mymap, 0, 0, false, true);
        }
    }
    AddLogbookStoryEntry(250);
    ParentClass.SeenAbbey = true;
    PMasterData->SeenAbbeyMotherAtGuild = true;
    Game.MiniMapRemoveMarker(Me);
    Game.SetQuestCardObjective(Game.GetActiveQuestName(), "TEXT_QUEST_GATEWAY_TO_HOOK_COAST_OBJECTIVE_03", "HeroGuildComplexInside", "HeroGuildComplexInside");
}

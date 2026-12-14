// CQ_NewOakValeIntroScript::PostAttackStuff() -- wait for the post-attack start marker to appear, then teleport the hero to it, put Oakvale in limbo, take the teddy bear, log the story, reset the camera and music, fade in, wait for the hero to reach his dad's trigger and play the "he's dead, Jim" cut-scene, then lift the limbo, restart the clock and close the post-attack quest
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local SCountBlock (= CCPPointerInfo) members m_references->RefCount, m_pfnDestroy->DeleteFunc, m_pObject->Data are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DBEB20, 1095 bytes.
// Callees: CCharString 0x0099EBF0 / ~ 0x0099EAE0, ~CScriptThing 0x004AA840 (and its inline body: counted-pimpl release,
//   operator delete 0x00BFE9BC, ~CBaseClass 0x0099A2E0), IsActiveThreadTerminating 0x00CB7940, AddLogbookStoryEntry
//   0x00CBE87F and IsDistanceBetweenThingsUnder 0x00CBE2FF and RunCutsceneMacro 0x00CBFB7D (all __fastcall); handle / cast
//   map / movie helpers as the landed CRockTrollTrigger::Main 0x00E0AD40; CGameScriptInterface slots 7, 8, 70, 72, 125, 280,
//   341, 370, 371, 374, 379, 416, 417, 440, 472, 648, 657, 697, 698.
// Layout: Game +0x40, TimeStoppedToken +0x4c, HesDeadJimStarted +0x51.
// Shape: the marker test's CScriptThing temporary is destroyed inline (VC7.1 inlines the dtor at that first site only).
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (wrapped, struct->class). Same bytes.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
//   Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
//   Cast map: the shared STLport 4.6 map (stlport/fable_map.h, retail branch), Ego_r.pdb spelling map<CCharString, CScriptGameResourceObjectScriptedThingBase>:
//   no-argument ctor 0x00CDBF70, ~map 0x00CDBFB0 and operator[] 0x00CD3D2E (the last two declared only, as 0x00D29880).
//   The tree destructor, clear 0x00CD3699 and _M_erase 0x00CD344A are other rows' COMDATs: declaration only here (NF178b).
//   CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
//   CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00dbeb20 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?PostAttackStuff@CQ_NewOakValeIntroScript@NScript@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#include "engine/EMusicSetType.h"
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#include "engine/EScriptAIPriority.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_NewOakValeIntroScript.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/fable_script_cutscene.h"
#include "engine/fable_script_distance.h"
#include "engine/CWideScreenMagicPauseEntities.h"
void FABLE_FASTCALL AddLogbookStoryEntry(long entry);
template<> std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>::map();
inline CScriptThing::~CScriptThing() {}

void NScript::CQ_NewOakValeIntroScript::PostAttackStuff()
{
    while (!Game.GetThingWithScriptName("M_PostAttackStart").IsAlive()) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game.CacheMusicSet(MUSIC_SET_CUTSCENE_DEAD_DAD);
    Game.EntityTeleportToThing(Game.GetHero(), Game.GetThingWithScriptName("M_PostAttackStart"), false);
    Game.SetVillageLimbo(Game.GetThingWithScriptName("V_OakVale"), true);
    Game.DisplayMoneyBag(false);
    Game.TakeObjectFromHero("OBJECT_TEDDY_BEAR_UNGIVEABLE");
    AddLogbookStoryEntry(20);
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    Game.CameraResetToViewBehindHero(0.0f);
    Game.CameraDefault();
    Game.CacheMusicSet(MUSIC_SET_CUTSCENE_GUILD_ARRIVAL);
    Game.FadeScreenIn();
    CScriptThing dadTrigger = Game.GetThingWithScriptName("MK_OVI_DADTRIGGER");
    while (!IsDistanceBetweenThingsUnder(Game.GetHero(), dadTrigger, 5.0f)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    DadFound = true;
    {
        CScriptGameResourceObjectScriptedThingBase hero;
        Game.StartScriptingEntity(Game.GetHero(), hero, SCRIPT_AI_PRIORITY_HIGHEST);
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
        cast["HERO"] = hero;
        CScriptGameResourceObjectMovieBase movie;
        Game.StartMovieSequence("", movie);
        CWideScreenMagicPauseEntities pause(Game);
        Game.FixMovieSequenceCamera(true);
        RunCutsceneMacro("CS_OAKVALEINTRO_HESDEADJIM", cast, 0, 0, false, true);
        Game.FixMovieSequenceCamera(false);
    }
    Game.SetVillageLimbo(Game.GetThingWithScriptName("V_OakVale"), false);
    Game.SetTimeAsStopped(false, StopTimeIndex);
    Game.DeactivateQuest("Q__OakValeIntro_PostAttack", 0);
    Game.ResetToDefaultTheme(0.0f);
    Game.StopOverrideMusic(false);
}

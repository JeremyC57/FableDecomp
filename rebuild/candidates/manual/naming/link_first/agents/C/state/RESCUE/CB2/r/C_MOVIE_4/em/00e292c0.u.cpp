// NScript::CQS_MeetSisterScript::CMeetSisterMessenger::Main() -- Arena exit, Theresa's messenger: wait until ArenaExterior is loaded, take the messenger
// Leaf: ?Main@CMeetSisterMessenger@CQS_MeetSisterScript@NScript@@EAEXXZ
//   (Me) and then the hero under scripted control (priority 4), cast them as "Messenger" and "Hero", play
//   CS_ARENA_LEAVE_THERESA_01 inside a paused movie sequence and remove the messenger from the world.
// Retail: Fable.exe @ 0x00E292C0, 791 bytes, plain `ret`.
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 (the cast map's head node; inline STLport ctor/dtor at the first wait loop,
//   out-of-line map dtor 0x00CDBFB0 at the later exits), map erase 0x00CD344A, map operator[] 0x00CD3D2E,
//   CCharString 0x0099EBF0 / 0x0099EAE0, CBaseObject ctor 0x0099A380 / dtor 0x0099A430, scripted-thing handle (vtable
//   0x0127094C) IsValid 0x00CD23B9 / Release 0x00CD2770 / operator= 0x008ABD10 / dtor 0x007E74D0, movie PImp dtor
//   0x006E7AB0, RunCutsceneMacro 0x00CBFB7D, CEntityScriptBase::IsActiveThreadTerminating 0x00F35B30.
//   CGameScriptInterface slots 7 NewScriptFrame, 8 StartScriptingEntity, 12 IsRegionLoaded, 70 GetHero, 108 RemoveThing,
//   370 StartMovieSequence, 379 PauseAllNonScriptedEntities.
// Literals: "ArenaExterior" 0x012C6148, "Hero" 0x012C4570, "Messenger" 0x012E22A0, "" 0x0122D70E,
//   "CS_ARENA_LEAVE_THERESA_01" 0x012E2284.
// Layout: CEntityScriptBase as the in-chunk CMK_GHC_HERO3 / CM_RestartMarker models (Game +0x04, Me +0x08, `lea ebx,[esi+8]`);
//   the cast map is the retail 12-byte STLport tree {head, size, compare} with 0x24-byte nodes, as the landed
//   NScript::CCS_PlayCutsceneScript::Main 0x00F01480.
// Shape: a plain `inline` map dtor -- VC expands it at the first early exit and calls the out-of-line copy at the rest
//   (__forceinline expands it everywhere; an out-of-line-only dtor loses the first expansion).
// Naming wave 35: identity reg 00e28e29 "MeetSisterMessenger" in 00e28de0; Alloc 00e28f70; vtable 012e2230 slot 1; PDB ?Main@CMeetSisterMessenger@CQS_MeetSisterScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CMeetSisterMessenger::Main (wave3/labels_alloc.tsv); PDB ?Main@CMeetSisterMessenger@CQS_MeetSisterScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CMeetSisterMessenger@@QAEXXZ`; this source now defines the PDB member (class model unchanged); same bytes.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_CAST_TREE_CLEAR_SIZE_PASS33
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CQS_MEETSISTERSCRIPT_MESSENGER
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CQS_MeetSisterScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_cutscene.h"
#include "engine/TRetVoid.h"
#include <new>

void NScript::CQS_MeetSisterScript::CMeetSisterMessenger::Main()
{
    TRetVoid _Fail_Val;
    std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
    while (!Game.IsRegionLoaded("ArenaExterior")) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    CScriptGameResourceObjectScriptedThingBase seh_me;
    CScriptGameResourceObjectScriptedThingBase seh_hero;
    if (seh_me.IsValid()) seh_me.Release();
    while (!Game.StartScriptingEntity(Me, seh_me, (EScriptAIPriority)4)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    Game.StartScriptingEntity(Game.GetHero(), seh_hero, (EScriptAIPriority)4);
    mymap["Hero"] = seh_hero;
    mymap["Messenger"] = seh_me;
    unsigned long movie_storage[sizeof(CScriptGameResourceObjectMovieBase) / sizeof(unsigned long)];
    CScriptGameResourceObjectMovieBase& speech_movie = *new (movie_storage) CScriptGameResourceObjectMovieBase;
    Game.StartMovieSequence("", speech_movie);
    CGameScriptInterfaceBase& game = Game;
    game.PauseAllNonScriptedEntities(true);
    RunCutsceneMacro("CS_ARENA_LEAVE_THERESA_01", mymap, 0, 0, false, true);
    Game.RemoveThing(Me, false, true);
    game.PauseAllNonScriptedEntities(false);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    speech_movie.PImp.CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    speech_movie.CScriptGameResourceObjectBase::~CScriptGameResourceObjectBase();
    if (true) speech_movie.CScriptGameResourceObjectMovieBase::~CScriptGameResourceObjectMovieBase();   // names the whole destructor, so that its body is compiled and the deleting destructor 0x006E7BD0 has its 87 bytes
}

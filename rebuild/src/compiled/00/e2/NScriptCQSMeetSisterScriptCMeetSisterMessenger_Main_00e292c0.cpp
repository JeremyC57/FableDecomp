// NScript::CQS_MeetSisterScript::CMeetSisterMessenger::Main() -- Arena exit, Theresa's messenger: wait until ArenaExterior is loaded, take the messenger (Me) and then the hero under scripted control, cast them as "Messenger" and "Hero", play CS_ARENA_LEAVE_THERESA_01 inside a paused movie sequence and remove the messenger from the world.
// Leaf: ?Main@CMeetSisterMessenger@CQS_MeetSisterScript@NScript@@EAEXXZ
// Inline-budget: `#pragma inline_depth(0)` round the movie handle's counted release (0x006E7AB0) at the one end of the movie, 0x00E2959E: Fable.exe calls it there and expands the rest of ~CScriptGameResourceObjectMovieBase, where VC7.1 on the plain local expands all of it. The handle stands in storage of its own and is ended by hand for that, as in the other movie rows. `if (false)` names the whole destructor and writes no byte in this function; with it the deleting destructor 0x006E7BD0 has the 87 bytes of Fable.exe, without it 46.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E292C0, 791 bytes, plain `ret`; entity-script vtable 0x012E2230 slot 1 (Alloc 0x00E28F70).
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 and the tree erase 0x00CD344A (the cast map's constructor, and its destructor at the first early
//   return, expanded), ~map 0x00CDBFB0 at the later ends, map operator[] 0x00CD3D2E, CCharString 0x0099EBF0 / ~ 0x0099EAE0, CBaseObject
//   0x0099A380 / ~ 0x0099A430, ScriptedThingBase IsValid 0x00CD23B9 / Release 0x00CD2770 / operator= 0x008ABD10 / ~ 0x007E74D0, the movie
//   handle's counted release 0x006E7AB0, RunCutsceneMacro 0x00CBFB7D, IsActiveThreadTerminating 0x00F35B30;
//   CGameScriptInterfaceBase slots 7, 8, 12, 70, 108, 370, 379.
// Strings: "ArenaExterior" 0x012C6148, "Hero" 0x012C4570, "Messenger" 0x012E22A0, "" 0x0122D70E, "CS_ARENA_LEAVE_THERESA_01" 0x012E2284.
// Layout: Ego_r.pdb CMeetSisterMessenger, 0x1c bytes: ParentClass +0x14, PMasterData +0x18.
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
    if (false) speech_movie.CScriptGameResourceObjectMovieBase::~CScriptGameResourceObjectMovieBase();   // names the whole destructor: the deleting destructor 0x006E7BD0 then has its 87 bytes; no byte here
}

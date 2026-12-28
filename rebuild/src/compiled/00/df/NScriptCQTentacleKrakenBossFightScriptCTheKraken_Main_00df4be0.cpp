// NScript::CQ_TentacleKrakenBossFightScript::CTheKraken::Main() -- the kraken boss entity script: set a conscious predicate over Me, run a frame, wait until the kraken's health reaches zero, then take the hero under scripted control and play CS_KRAKEN_OUTRO in a paused movie sequence, and idle until the script is done
// Inline-budget: /Og- with `#pragma optimize("g",on)` and /d2vol8 select VC7.1's budget inliner (docs/pipeline/GOTCHAS.md, 0x00D17A80), which leaves the movie handle's counted release 0x006E7AB0 called in the expanded ~CScriptGameResourceObjectMovieBase, as in the landed 0x00D0FE80; its unused movie copies are retail's; `#pragma inline_depth(0)` around the two cancellation returns of the health wait keeps ~CScriptGameResourceObjectScriptedThingBase 0x007E74D0 called there
// Leaf: ?Main@CTheKraken@CQ_TentacleKrakenBossFightScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3 /Og- /d2vol8
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DF4BE0, 531 bytes; entity-script vtable 0x012DE5AC slot 1 (Alloc 0x00DF4730).
// Callees: CIsThingConscious (vtable 0x012C2FE8) over CScriptThing copy 0x004ABE90 / ~CScriptThing 0x004AA840, SetPredicate 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, CBaseObject 0x0099A380 / ~ 0x0099A430, ScriptedThingBase operator= 0x008ABD10 / ~ 0x007E74D0, the cast
//   map 0x00CDBF70 / 0x00CDBFB0 / 0x00CD3D2E, the movie handle's counted release 0x006E7AB0, RunCutsceneMacro 0x00CBFB7D, CCharString 0x0099EBF0 /
//   ~ 0x0099EAE0; CGameScriptInterfaceBase slots 7 NewScriptFrame, 8 StartScriptingEntity, 70 GetHero, 264 GetHealth, 370 StartMovieSequence, 379
//   PauseAllNonScriptedEntities.
// Layout: Ego_r.pdb CTheKraken, 0x1c bytes: ParentClass +0x14, PMasterData +0x18.
// Locals: FableWin.pdb (seh_me, built and never used; seh_Hero, mymap, speech_movie, PauseMyEntitiesPlease, _Fail_Val); the one-member SpeechMovie
//   scope is inferred from the cleanup order, as in 0x00D0FE80 (the PDB has the plain local speech_movie).
#ifdef _MSC_VER
#pragma optimize("g", on)
#endif
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_SPEECH_SCOPE
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_SCOPED_MOVIE_PASS33
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
#define FABLE_RETAIL_CQ_TENTACLEKRAKENBOSSFIGHTSCRIPT_CTHEKRAKEN
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_map.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_TentacleKrakenBossFightScript.h"
#include "engine/CIsThingConscious.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_cutscene.h"
#include "engine/TRetVoid.h"
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }

void NScript::CQ_TentacleKrakenBossFightScript::CTheKraken::Main()
{
    TRetVoid _Fail_Val;
    SetPredicate(CIsThingConscious(Me));
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    CScriptGameResourceObjectScriptedThingBase seh_me;
    while (!(Game.GetHealth(Me) <= 0.0f)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    }
    if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    {
        CScriptGameResourceObjectScriptedThingBase seh_Hero;
        Game.StartScriptingEntity(Game.GetHero(), seh_Hero, (EScriptAIPriority)4);
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
        mymap["Hero"] = seh_Hero;
        SpeechMovie speech;
        Game.StartMovieSequence("", speech.movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
        RunCutsceneMacro("CS_KRAKEN_OUTRO", mymap, 0, 0, false, true);
    }
    while (true) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
}

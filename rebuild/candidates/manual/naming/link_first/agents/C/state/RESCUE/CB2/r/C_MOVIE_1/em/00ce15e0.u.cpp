// NScript::CPersonalScript_GlobalThingsScript::CTargetForKey::Main() -- the Minion Camp silver-key target: set an alive predicate over Me; once the target is done or the Minion Camp quest is active, remove Me (the later code still runs); otherwise wait until Me is hit, then make the silver key at "GenerateKeyHere", play CS_STANDING_STONE with the hero inside a paused movie sequence, make the end-game focal site persistent and give it the "nothing stuck" click text, mark the target done and remove Me
// Inline-budget: /Og- with `#pragma optimize("g",on)` and /d2vol8 select VC7.1's budget inliner (docs/pipeline/GOTCHAS.md, 0x00D17A80), which leaves the movie handle's counted release 0x006E7AB0 called in the expanded ~CScriptGameResourceObjectMovieBase, as in the landed 0x00D0FE80; its unused movie copies are retail's
// Leaf: ?Main@CTargetForKey@CPersonalScript_GlobalThingsScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3 /Og- /d2vol8
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CE15E0, 954 bytes, plain `ret`; entity-script vtable 0x012C3418 slot 1.
// Callees: CIsThingAlive (vtable 0x012C32F0) over CScriptThing copy 0x004ABE90 / ~CScriptThing 0x004AA840, SetPredicate 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, CCharString 0x0099EBF0 / ~ 0x0099EAE0, CBaseObject 0x0099A380 / operator= 0x0099A3B0 / ~ 0x0099A430,
//   CCountedPointer<ScriptedThingBase>::operator= 0x008AB1E0, ~ScriptedThingBase 0x007E74D0, the cast map 0x00CDBF70 / 0x00CDBFB0 / 0x00CD3D2E,
//   the movie handle's counted release 0x006E7AB0, RunCutsceneMacro 0x00CBFB7D; CScriptThing slots 21 MsgIsHitBy and 4 SetDataString (expanded, as
//   the home 0x004AA930 has it); CGameScriptInterfaceBase slots 7, 8, 70, 72, 77, 99, 108, 284, 370, 376, 379, 477.
// Layout: Ego_r.pdb CTargetForKey, 0x20 bytes: ParentClass +0x14, PMasterData +0x18, TargetForKeyDone +0x1c.
// Locals: FableWin.pdb (PutKeyHere, seh_hero, mymap, speech_movie, PauseMyEntitiesPlease, Stone, _Fail_Val); the one-member SpeechMovie scope is
//   inferred from the cleanup order, as in 0x00D0FE80 (the PDB has the plain local speech_movie).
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
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY
#define FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_map.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CPersonalScript_GlobalThingsScript.h"
#include "engine/CIsThingAlive.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_cutscene.h"
#include "engine/TRetVoid.h"
// Expanded at this row's one site, text of the home 0x004AA930.
inline NScript::CIsThingAlive::~CIsThingAlive() { }
inline void CScriptThing::SetDataString(const CCharString& data) { if (!PImp.IsNull()) PImp->SetDataString(data); }

void NScript::CPersonalScript_GlobalThingsScript::CTargetForKey::Main()
{
    TRetVoid _Fail_Val;
    SetPredicate(CIsThingAlive(Game.GetHero()));
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    if (TargetForKeyDone || Game.IsQuestActive("Q_MinionCamp")) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game.RemoveThing(Me, false, true);
    }
    while (!Me.MsgIsHitBy("")) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    CScriptThing PutKeyHere = Game.GetNearestWithScriptName(Me, "GenerateKeyHere");
    {
        CScriptGameResourceObjectScriptedThingBase seh_hero;
        Game.StartScriptingEntity(Game.GetHero(), seh_hero, (EScriptAIPriority)4);
        Game.CreateObjectOnEntity("OBJECT_SILVER_KEY", PutKeyHere, "");
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
        mymap["HERO"] = seh_hero;
        SpeechMovie speech;
        Game.StartMovieSequence("", speech.movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
        Game.Pause(1.0f);
        RunCutsceneMacro("CS_STANDING_STONE", mymap, 0, 0, false, true);
    }
    CScriptThing Stone = Game.GetThingWithScriptName("EndGameFocalSite");
    Game.SetThingPersistent(Stone, true);
    Stone.SetDataString("TXT_CLICK_NOTHING_STUCK");
    TargetForKeyDone = true;
    Game.RemoveThing(Me, false, true);
}

// NScript::CQ_BreakSiegeScript::CKG_ChiefBreakSiege::Main() -- Break the Siege, the bandit chief: wait until the hero is let into the town, take the chief under control and walk him to his hut,
//   telling the hero to stop bothering him whenever spoken to; when the end starts, play CS_BREAKSIEGE_DEFEAT (hero alive, mission failed) or CS_BREAKSIEGE_VICTORY, then make the chief killable
// Inline-budget: /Og- with `#pragma optimize("g", on)` and /d2vol8 -- VC7.1's second inliner, as in the landed 0x00D0FE80: the movie's counted release 0x006E7AB0 stays a call at 0x00D22EBD
//   and the deleting destructor of the movie base expands it (87 bytes, home 0x006E7BD0). The build setting behind it is not known.
// Inline-budget: `#pragma inline_depth(0)` round single statements -- /d2vol gives the whole function one value and cannot keep a call at one site. Retail calls the handle's constructor 0x007E72A0 for
//   the two seh_hero (0x00D22C00, 0x00D22D4D). It calls the handle's destructor 0x007E74D0 at 0x00D2299D for the return after the check at 0x00D22990, and ~CScriptThing 0x004AA840 twice and
//   0x007E74D0 at 0x00D22F10 to 0x00D22F22 for the returns after the checks at 0x00D22A38, 0x00D22A54, 0x00D22AB8, 0x00D22B7B, 0x00D22B9C, 0x00D22BB5, 0x00D22BEF and 0x00D22D3C.
// Leaf: ?Main@CKG_ChiefBreakSiege@CQ_BreakSiegeScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3 /Og- /d2vol8
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D22880, 1711 bytes, thiscall.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Slot 1 of the class table 0x012CAF00.
#ifdef _MSC_VER
#pragma optimize("g", on)
#endif
#define FABLE_RETAIL_SCOPED_MOVIE_PASS33
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_SPEECH_SCOPE
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY
#define FABLE_RETAIL_NOSTRO_CREATURE_GENERATION_PASS30
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#include "engine/CCountedPointer.h"
#include "engine/CQ_BreakSiegeScript.h"
#include "engine/CIsThingAlive.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_cutscene.h"
#include "engine/fable_script_distance.h"
#include "engine/TRetVoid.h"
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }

void NScript::CQ_BreakSiegeScript::CKG_ChiefBreakSiege::Main()
{
    TRetVoid _Fail_Val;
    SetPredicate(CIsThingAlive(Me));
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    CScriptGameResourceObjectScriptedThingBase seh_me;
    while (!ParentClass.HeroLetInTown && !ParentClass.EndCutsceneStarts) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    Game.Pause(1.0f);
    ParentClass.ChiefRefusesDemands = true;
    if (seh_me.IsValid()) seh_me.Release();
    while (!Game.StartScriptingEntity(Me, seh_me, (EScriptAIPriority)4)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    if (IsActiveThreadTerminating()) return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    CScriptThing ChiefHutMarker = Game.GetThingWithScriptName("MB_ChiefHut");
    CScriptThing Prisoner = Game.GetThingWithScriptName("ImprisonedBanditLeader");
    while (IsDistanceBetweenThingsOver(Me, ChiefHutMarker, 2.0f) && !ParentClass.EndCutsceneStarts) {
        Game.NewScriptFrame();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        if (IsActiveThreadTerminating()) return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        if (!seh_me.IsPerformingScriptTask()) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            if (IsActiveThreadTerminating()) return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            seh_me.MoveToPosition(ChiefHutMarker.GetPos(), 0.0f, (EScriptEntityMoveType)0, false, true);
        }
        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            if (IsActiveThreadTerminating()) return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            seh_me.ClearCommands();
            Game.EntitySetFacingAngleTowardsThing(Me, Game.GetHero(), false);
            long HLStyleConversationIndex = Game.AddNewConversation(Me, false, false);
            Game.AddPersonToConversation(HLStyleConversationIndex, Game.GetHero());
            Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_018_CHIEF_STOP_BOTHERING_ME_10", false, Me, Game.GetHero());
            Game.Pause(3.0f);
        }
    }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    if (IsActiveThreadTerminating()) return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    while (!ParentClass.EndCutsceneStarts) {
        Game.NewScriptFrame();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        if (IsActiveThreadTerminating()) return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    if (IsActiveThreadTerminating()) return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    if (Game.GetHero().IsAlive() && ParentClass.MissionFailed) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        if (IsActiveThreadTerminating()) return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        CScriptGameResourceObjectScriptedThingBase seh_hero;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        Game.StartScriptingEntity(Game.GetHero(), seh_hero, (EScriptAIPriority)4);
        Game.SheatheHeroWeapons();
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
        mymap["HERO"] = seh_hero;
        mymap["CHIEF"] = seh_me;
        SpeechMovie speech;
        Game.StartMovieSequence("", speech.movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
        Game.FixMovieSequenceCamera(true);
        RunCutsceneMacro("CS_BREAKSIEGE_DEFEAT", mymap, 0, 0, false, true);
        Game.FixMovieSequenceCamera(false);
        seh_me.Release();
    } else if (ParentClass.MissionSucceeded) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        if (IsActiveThreadTerminating()) return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        CScriptGameResourceObjectScriptedThingBase seh_hero;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        Game.StartScriptingEntity(Game.GetHero(), seh_hero, (EScriptAIPriority)4);
        Game.SheatheHeroWeapons();
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
        mymap["HERO"] = seh_hero;
        mymap["CHIEF"] = seh_me;
        SpeechMovie speech;
        Game.StartMovieSequence("", speech.movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
        Game.FixMovieSequenceCamera(true);
        RunCutsceneMacro("CS_BREAKSIEGE_VICTORY", mymap, 0, 0, false, true);
        Game.FixMovieSequenceCamera(false);
        seh_me.Release();
    }
    ParentClass.EndCutsceneDone = true;
    Game.EntitySetAsKillable(Me, false, false);
    Game.EntitySetAsToAddToComboMultiplierWhenHit(Me, false);
}

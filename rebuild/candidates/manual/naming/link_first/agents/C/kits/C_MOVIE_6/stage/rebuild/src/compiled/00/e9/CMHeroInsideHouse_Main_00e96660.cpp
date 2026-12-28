// NScript::CV_HauntedHouseScript::CM_HeroInsideHouse::Main() -- haunted house: lock the door behind the hero once inside, raise the two small red forcefields and a physical barrier, call the
//   bodyguards, play CS_HAUNTED_DOORCLOSES; when the cellar door is open, remove the four things, play the two "_OFF" effects and enable teleporting
// Inline-budget: /Og- with `#pragma optimize("g", on)` and /d2vol8 -- VC7.1's second inliner, as in the landed 0x00D0FE80: it expands the thing's destructor in the first return (0x00E96780) and
//   the null test of GetPos at 0x00E96777, 0x00E9681F, 0x00E96B45 and 0x00E96BB0. The counted pointer of CScriptThing is a forced specialisation, because retail expands it at 0x00E9678A.
// Inline-budget: `#pragma inline_depth(0)` round single statements -- /d2vol gives the whole function one value and cannot keep a call at one site. Retail calls ~CScriptThing 0x004AA840 for the return
//   after the check at 0x00E96716 (0x00E96C1D), for the temporary of CreatePhysicalBarrier (0x00E968E8), for those of the two "_OFF" effects (0x00E96B75, 0x00E96BE0) and at the end of the block
//   (0x00E96BF9 to 0x00E96C1D); the returns after 0x00E96950 and 0x00E96978 call the handle's destructor 0x007E74D0 (0x00E96985) and those five, the returns after 0x00E96AA2 and 0x00E96AB9 the five.
// FableWin.pdb has a local _Fail_Val of the empty class TRetVoid for the returns; as in 0x00D22880 the returns are plain, its empty Return() would take a part of the budget.
// Leaf: ?Main@CM_HeroInsideHouse@CV_HauntedHouseScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3 /Og- /d2vol8
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E96660, 1482 bytes, thiscall.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Slot 1 of the class table 0x012ECD20.
#ifdef _MSC_VER
#pragma optimize("g", on)
#endif
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_SPEECH_SCOPE
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#define FABLE_RETAIL_SCRIPT_RESOURCE_BASE_EXPAND_PASS31
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_HAUNTEDHOUSE_DECLS
#define FABLE_RETAIL_CM_HEROINSIDEHOUSE_MEMBERS
#define FABLE_RETAIL_HAUNTED_THING_MEMBERS_PASS31
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "engine/CCountedPointer.h"
class CScriptThing;
template<> FABLE_FORCEINLINE CCountedPointer<CScriptThing>::~CCountedPointer()
{
    if (Info) {
        --Info->RefCount;
        if (Info->RefCount == 0) {
            Info->DeleteFunc(Info->Data);
            delete Info;
        }
    }
    Data = 0;
    Info = 0;
}

#include "engine/CV_HauntedHouseScript.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_cutscene.h"
#include "engine/fable_script_distance.h"

void NScript::CV_HauntedHouseScript::CM_HeroInsideHouse::Main()
{
    {   // the things end at the closing brace of this block, see there
    CScriptThing LockableDoor = Game.GetThingWithScriptName("DoorToLock");
    Game.OpenDoor(LockableDoor);
    Game.EntitySetAsDrawable(LockableDoor, false);
    while (!IsDistanceBetweenThingsUnder(Me, Game.GetHero(), 1.0f)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
    }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    if (IsActiveThreadTerminating()) return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    CScriptThing FXBarrier = Game.GetThingWithScriptName("BarrierHere");
    CScriptThing Forcefield1 = Game.CreateEffect("NEW_RED_FORCEFIELD_IDLE_SMALL_01", FXBarrier.GetPos(), "", 0.0f, false, false);
    CScriptThing Forcefield2 = Game.CreateEffect("NEW_RED_FORCEFIELD_IDLE_SMALL_02", FXBarrier.GetPos(), "", 0.0f, false, false);
    Game.SetTeleportingAsActive(false);
    ParentClass.SendBodyguardsToTheRightPlace("HH_BGuard1", "HH_BGuard2");
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    CScriptThing PhysBarrier = Game.CreatePhysicalBarrier(8.0f, Game.GetThingWithScriptName("M_ThePhysBarrier").GetPos(), 0, "");
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    {
        CScriptGameResourceObjectScriptedThingBase seh_Hero;
        if (seh_Hero.IsValid()) seh_Hero.Release();
        while (!Game.StartScriptingEntity(Game.GetHero(), seh_Hero, (EScriptAIPriority)4)) {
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
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
        mymap["HERO"] = seh_Hero;
        {
            SpeechMovie speech;
            Game.StartMovieSequence("", speech.movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
            RunCutsceneMacro("CS_HAUNTED_DOORCLOSES", mymap, 0, 0, false, true);
        }
    }
    ParentClass.InHouse = true;
    while (!ParentClass.CellarDoorOpen) {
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
    Game.SetTeleportingAsActive(true);
    Game.RemoveThing(PhysBarrier, false, true);
    Game.RemoveThing(LockableDoor, false, true);
    Game.RemoveThing(Forcefield1, false, true);
    Game.RemoveThing(Forcefield2, false, true);
    {
        // Descriptive locals (FSE's parameter names; FableWin.pdb has none here): the position is read before the statement whose CScriptThing temporary retail ends by a call.
        CCharString boneName("");
        CCharString effectName("NEW_RED_FORCEFIELD_IDLE_SMALL_01_OFF");
        const C3DVector& position = FXBarrier.GetPos();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        Game.CreateEffect(effectName, position, boneName, 0.0f, false, false);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    }
    {
        CCharString boneName("");
        CCharString effectName("NEW_RED_FORCEFIELD_IDLE_SMALL_02_OFF");
        const C3DVector& position = FXBarrier.GetPos();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        Game.CreateEffect(effectName, position, boneName, 0.0f, false, false);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    }
    // Retail ends the five things of this block by calls to 0x004AA840 (0x00E96BF9 to 0x00E96C1D).
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}

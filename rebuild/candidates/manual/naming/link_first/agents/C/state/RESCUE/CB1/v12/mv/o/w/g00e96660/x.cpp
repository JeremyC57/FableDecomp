// CM_HeroInsideHouse::Main() -- haunted house: lock the door behind the hero once he is inside, raise the two small red
//   forcefields and a physical barrier, call the bodyguards, play CS_HAUNTED_DOORCLOSES; when the parent's clear flag is set
//   drop everything, play the two "_OFF" effects and enable teleporting
// Leaf: ?Main@CM_HeroInsideHouse@
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Shape: the barrier-here position is a __forceinline null-test accessor (the per-function inline budget otherwise puts the
//   "_OFF" lines out of line); the physical-barrier position is a virtual GetPos on the GetThingWithScriptName temporary,
//   which VC7.1 hoists ahead of the by-value "" argument. Handle ctor inline, dtor 0x007E74D0 / operator= 0x008ABD10 out of line.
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
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF

void NScript::CV_HauntedHouseScript::CM_HeroInsideHouse::Main()
{
    {
    CScriptThing door = Game.GetThingWithScriptName("DoorToLock");
    Game.OpenDoor(door);
    Game.EntitySetAsDrawable(door, false);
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
    CScriptThing here = Game.GetThingWithScriptName("BarrierHere");
    CScriptThing field1 = Game.CreateEffect("NEW_RED_FORCEFIELD_IDLE_SMALL_01", here.GetPos(), "", 0.0f, false, false);
    CScriptThing field2 = Game.CreateEffect("NEW_RED_FORCEFIELD_IDLE_SMALL_02", here.GetPos(), "", 0.0f, false, false);
    Game.SetTeleportingAsActive(false);
    ParentClass.SendBodyguardsToTheRightPlace("HH_BGuard1", "HH_BGuard2");
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    CScriptThing barrier = Game.CreatePhysicalBarrier(8.0f, Game.GetThingWithScriptName("M_ThePhysBarrier").GetPos(), 0, "");
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    {
        CScriptGameResourceObjectScriptedThingBase seh_hero;
        if (seh_hero.IsValid()) seh_hero.Release();
        while (!Game.StartScriptingEntity(Game.GetHero(), seh_hero, (EScriptAIPriority)4)) {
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
        mymap["HERO"] = seh_hero;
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
    Game.RemoveThing(barrier, false, true);
    Game.RemoveThing(door, false, true);
    Game.RemoveThing(field1, false, true);
    Game.RemoveThing(field2, false, true);
    {
        CCharString bone("");
        CCharString name("NEW_RED_FORCEFIELD_IDLE_SMALL_01_OFF");
        const C3DVector& position = here.GetPos();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        Game.CreateEffect(name, position, bone, 0.0f, false, false);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    }
    {
        CCharString bone("");
        CCharString name("NEW_RED_FORCEFIELD_IDLE_SMALL_02_OFF");
        const C3DVector& position = here.GetPos();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        Game.CreateEffect(name, position, bone, 0.0f, false, false);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}

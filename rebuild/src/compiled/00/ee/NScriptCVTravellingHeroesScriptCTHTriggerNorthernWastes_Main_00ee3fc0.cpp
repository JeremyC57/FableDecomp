// NScript::CV_TravellingHeroesScript::CTH_Trigger_NorthernWastes::Main() -- the Northern Wastes trigger: while it is alive, make it persistent, wait until the hero is within 5 units, then play the snow-rose cutscene and remove the trigger
// Leaf: ?Main@CTH_Trigger_NorthernWastes@CV_TravellingHeroesScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EE3FC0, 219 bytes, thiscall, plain `ret` (private virtual, entity vtable slot 1).
// Identity (proven): slot 1 (Main) of the RTTI-less entity vtable 0x012F4438, which the landed
//   NScript::CV_TravellingHeroesScript::CTH_Trigger_NorthernWastes::Alloc 0x00EE1AF0 stores (site 0x00EE1B24); Ego_r.pdb has ?Main@CTH_Trigger_NorthernWastes@CV_TravellingHeroesScript@NScript@@EAEXXZ.
//   Entity slot order (landed Init / OnPredicateFail rows, Ego_r.pdb CEntityScriptBase): 0 dtor, 1 Main, 2 Init,
//   3 GetParentScript, 4 OnPersist, 5 OnPredicateFail, 6 OnInterrupted.
// Layout: Ego_r.pdb CTH_Trigger_NorthernWastes (entity offsets equal retail): ParentClass +0x14, PMasterData +0x18, members from +0x1c;
//   the parent level script's members sit at Ego_r offset - 0x14 (retail CScriptBase is 0x40).
// Callees: NScript::CIsThingAlive (vtable 0x012C32F0, inline ctor over CScriptThing copy 0x004ABE90, out-of-line dtor
//   0x00E241B0), SetPredicate 0x00F35B10, IsActiveThreadTerminating 0x00F35B30, IsDistanceBetweenThingsUnder 0x00CBE2FF
//   (__fastcall), CV_TravellingHeroesScript::PlayCutscene 0x00EE2DB0 ("CS_TRAVHERO_SNOWROSE" 0x012F46A0 built in its by-value
//   slot), CCharString(const char*, long) 0x0099EBF0; interface slots 7 NewScriptFrame, 477 SetThingPersistent, 70 GetHero,
//   108 RemoveThing.
// Model: the script's classes are the shared headers' now; no class of its own.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTH_TRIGGER_NORTHERNWASTES_OVERRIDES
#define FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_THUNDER
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CV_TravellingHeroesScript.h"
inline CScriptThing::~CScriptThing() { }   // 0x004AA840
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
using NScript::CIsThingAlive;

inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
inline void NScript::CV_TravellingHeroesScript::CTH_Trigger_NorthernWastes::Main()
{
    {
        CIsThingAlive predicate(Me);
        SetPredicate(predicate);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    Game->SetThingPersistent(Me, true);
    while (!IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 5.0f)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    ParentClass.PlayCutscene("CS_TRAVHERO_SNOWROSE");
    Game->RemoveThing(Me, false, true);
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CV_TravellingHeroesScript::CTH_Trigger_NorthernWastes& other) { return new NScript::CV_TravellingHeroesScript::CTH_Trigger_NorthernWastes(other); }
}

// NScript::CPersonalScript_EmptyScript::CGhostDude::Main() -- the see-through man: made half transparent and unkillable, takes scripting control, then forever waits until he is set on fire ("You set the see through man on fire!") and until the fire goes out ("He's gone out now."), showing each message for 2.2 seconds
// Leaf: ?Main@CGhostDude@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EF45B0, length 518 bytes (+ int3 padding).
// Callees: the entity-script machinery of the landed CDyingVillager::Main 0x00D7F460 (CIsThingAlive predicate, SetPredicate
//   0x00F35B10, IsActiveThreadTerminating 0x00F35B30, scripted-thing handle 0x0099A380 / 0x00CD23B9 / 0x00CD2770 / 0x007E74D0),
//   the predicate's out-of-line destructor 0x00E241B0 (as in the landed CHHUndead::Main 0x00E95E80); GameCalls slots
//   7 NewScriptFrame, 8 StartScriptingEntity, 111 ShowOnScreenMessage, 510 EntitySetAlpha, 517 EntitySetAsKillable,
//   584 IsThingOnFire.
// Data: "You set the see through man on fire!" 0x012F64D4, "He's gone out now." 0x012F64C0.
// Layout: Ego_r.pdb CGhostDude: CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18.
// Naming wave 35: identity reg 00ef0544 "GhostDude" in 00ef0090; Alloc 00ef44d0; vtable 012f64a4 slot 1; PDB ?Main@CGhostDude@CPersonalScript_EmptyScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CGhostDude::Main (wave3/labels_alloc.tsv); PDB ?Main@CGhostDude@CPersonalScript_EmptyScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CGhostDude@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic)); same bytes. Also: global 0x01375748 respelled NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations.
// Model: the local classes are gone (GameCalls, CCountedPointer, CScriptThing, the predicates, the handle, the script class): all are the shared headers' now.
#define FABLE_RETAIL_SCRIPT_FOR_MACRO   // the `for` macro of register_scripts.obj, engine/CEntityScriptBase.h
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CPersonalScript_EmptyScript.h"
inline CScriptThing::~CScriptThing() { }

inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
// Fidelity: scaffolding, not retail. In Fable.exe's object other scripts used the handle before this Main; here this helper does.
namespace {
void UseScriptedThingHandle() { CScriptGameResourceObjectScriptedThingBase handle; }
}
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
// The endless loop is a `for` under the unit's macro, with the script language's check behind it: FableWin.exe tests a constant and jumps to that check at
//   the head of the loop (0x03AF434D). With this form VC7.1 calls ~CScriptGameResourceObjectScriptedThingBase 0x007E74D0 where Fable.exe does, without a control.
inline void NScript::CPersonalScript_EmptyScript::CGhostDude::Main()
{
 {
     NScript::CIsThingAlive predicate(Me);
     SetPredicate(predicate);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
 }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
 Game->NewScriptFrame();
 if (IsActiveThreadTerminating()) return;
 Game->EntitySetAlpha(Me, 0.5f, true);
 Game->EntitySetAsKillable(Me, false, true);
 CScriptGameResourceObjectScriptedThingBase handle;
 if (handle.IsValid())
  handle.Release();
 while (!Game->StartScriptingEntity(Me, handle, SCRIPT_AI_PRIORITY_HIGHEST)) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 for (;; Game->NewScriptFrame()) {
  if (IsActiveThreadTerminating()) return;
  while (!Game->IsThingOnFire(Me)) {
   Game->NewScriptFrame();
   if (IsActiveThreadTerminating()) return;
  }
  if (IsActiveThreadTerminating()) return;
  Game->ShowOnScreenMessage("You set the see through man on fire!", 2.2f);
  while (Game->IsThingOnFire(Me)) {
   Game->NewScriptFrame();
   if (IsActiveThreadTerminating()) return;
  }
  if (IsActiveThreadTerminating()) return;
  Game->ShowOnScreenMessage("He's gone out now.", 2.2f);
 }
 if (IsActiveThreadTerminating()) return;
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CPersonalScript_EmptyScript::CGhostDude& other) { return new NScript::CPersonalScript_EmptyScript::CGhostDude(other); }
}

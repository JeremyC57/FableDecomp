// NScript::CPersonalScript_EmptyScript::CGhostDude::Main() -- the see-through man: made half transparent and unkillable, takes scripting control, then forever waits until he is set on fire ("You set the see through man on fire!") and until the fire goes out ("He's gone out now."), showing each message for 2.2 seconds
// Inline-budget: #pragma inline_depth(0) -- one terminate check (first fire wait). Fable.exe calls the implicit ~CScriptGameResourceObjectScriptedThingBase 0x007E74D0 at every exit; the class table
//   needs the body in sight (??_G 0x007E7520, 87 bytes, has it expanded). Without the pragma Main expands the call there (588 v 518 bytes).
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

void NScript::CPersonalScript_EmptyScript::CGhostDude::Main()
{
 SetPredicate(NScript::CIsThingAlive(Me));
 Game->NewScriptFrame();
 if (IsActiveThreadTerminating()) return;
 Game->EntitySetAlpha(Me, 0.5f, true);
 Game->EntitySetAsKillable(Me, false, true);
 CScriptGameResourceObjectScriptedThingBase handle;
 if (handle.IsValid())
  handle.Release();
 while (!Game->StartScriptingEntity(Me, handle, (EScriptAIPriority)4)) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 while (!IsActiveThreadTerminating()) {
  while (!Game->IsThingOnFire(Me)) {
   Game->NewScriptFrame();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
   if (IsActiveThreadTerminating()) return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
  }
  if (IsActiveThreadTerminating()) return;
  Game->ShowOnScreenMessage("You set the see through man on fire!", 2.2f);
  while (Game->IsThingOnFire(Me)) {
   Game->NewScriptFrame();
   if (IsActiveThreadTerminating()) return;
  }
  if (IsActiveThreadTerminating()) return;
  Game->ShowOnScreenMessage("He's gone out now.", 2.2f);
  Game->NewScriptFrame();
 }
}

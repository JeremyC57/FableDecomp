// NScript::CQ_HangingTreeEvilScript::CHTE_AssaultGuard::Main() -- Hanging Tree (evil) assault guard: takes scripting control, turns on the hero, then follows the hero while both the hero is far from it and it is far from the nearest freedom fighter; then clears its commands and keeps attacking freedom fighters (waiting for each to die and picking a random new one) until none is alive, finally targeting the hero
// Leaf: ?Main@CHTE_AssaultGuard@CQ_HangingTreeEvilScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D6AEA0, length 721 bytes (+ int3 padding).
// Copies (2026-12-28): ported to the shared headers; the row-local handle class with a declared destructor wrote a 30-byte ??_G 0x007E7520.
// Callees: the entity-script machinery of the landed CDyingVillager::Main 0x00D7F460 (CIsThingAlive predicate, SetPredicate
//   0x00F35B10, IsActiveThreadTerminating 0x00F35B30, scripted-thing handle 0x0099A380 / 0x00CD23B9 / 0x00CD2770 / 0x007E74D0,
//   ~CScriptThing 0x004AA840) plus FollowThing 0x007E7320, ClearCommands 0x007E7360, IsDistanceBetweenThingsOver 0x00CBE3EA
//   (__fastcall), CCountedPointer::operator= 0x00704580 (byte-identical CDiskFileWin32 copy), CScriptThing::IsAlive (slot 75);
//   GameCalls slots 7 NewScriptFrame, 8 StartScriptingEntity, 70 GetHero, 74 GetRandomThingWithScriptName,
//   77 GetNearestWithScriptName, 451 GiveThingBestEnemyTarget, 597 EntitySetThingAsEnemyOfThing.
// Data: "HTE_FreedomFighter" 0x012D2050.
// Layout: Ego_r.pdb CHTE_AssaultGuard: CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18.
// Shape: the attack loop's head test is the inline impl check `Data && Data->IsAlive()`; the inner wait calls the
//   CScriptThing virtual; the reassignment goes through the inline CScriptThing copy-assign (PImp only).
// Naming wave 35: identity reg 00d696e7 "HTE_AssaultGuard" in 00d69480; Alloc 00d6ad70; vtable 012d223c slot 1; PDB ?Main@CHTE_AssaultGuard@CQ_HangingTreeEvilScript@NScript@@; refs=1; was under-qualified CHTE_AssaultGuard::Main (wave3/labels_alloc.tsv); PDB ?Main@CHTE_AssaultGuard@CQ_HangingTreeEvilScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CHTE_AssaultGuard@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic)); same bytes. Also: global 0x01375748 respelled NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations.
// Model: shared headers only (CScriptThing, CEntityScriptBase, CGameScriptInterfaceBase, the CBaseObject-family handle with its implicit
//   destructor, CIsThingAlive). The implicit handle destructor makes the class table's ??_G 0x007E7520 and ~ 0x007E74D0 the home's bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
class CScriptThing;
template <> CCountedPointer<CScriptThing>& CCountedPointer<CScriptThing>::operator=(const CCountedPointer<CScriptThing>&);   // 0x00704580
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/C3DVector.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST = 0, SCRIPT_AI_PRIORITY_LOW = 1, SCRIPT_AI_PRIORITY_MEDIUM = 2, SCRIPT_AI_PRIORITY_HIGH = 3, SCRIPT_AI_PRIORITY_HIGHEST = 4 };
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
bool FABLE_FASTCALL IsDistanceBetweenThingsOver(const CScriptThing& a, const CScriptThing& b, float distance);    // 0x00CBE3EA
struct CScriptThingView {
    void* vptr; void* Data; void* Info;
    const CScriptThing& Thing() const { return *reinterpret_cast<const CScriptThing*>(this); }
};
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }

namespace NScript {
class CQ_HangingTreeEvilScript {    // the PDB owner script; only its nested entity class is modelled here
public:
    class CHTE_AssaultGuard;
};
}
using NScript::CQ_HangingTreeEvilScript;
namespace NScript {
class CQ_HangingTreeEvilScript::CHTE_AssaultGuard : public CEntityScriptBase {
public:
 virtual CScriptBase* GetParentScript() const;
 CQ_HangingTreeEvilScript* ParentClass;              // +0x14
 void* PMasterData;                                  // +0x18
private:
    virtual void Main();                          // PDB ?Main@CHTE_AssaultGuard@CQ_HangingTreeEvilScript@NScript@@EAEXXZ
};
}
void NScript::CQ_HangingTreeEvilScript::CHTE_AssaultGuard::Main()
{
 SetPredicate(NScript::CIsThingAlive(Me));
 Game->NewScriptFrame();
 if (IsActiveThreadTerminating()) return;
 CScriptGameResourceObjectScriptedThingBase handle;
 if (handle.IsValid())
  handle.Release();
 while (!Game->StartScriptingEntity(Me, handle, SCRIPT_AI_PRIORITY_HIGH)) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 Game->EntitySetThingAsEnemyOfThing(Me, Game->GetHero());
 CScriptThing target = Game->GetNearestWithScriptName(Me, "HTE_FreedomFighter");
 while (IsDistanceBetweenThingsOver(Game->GetHero(), Me, 5.0f) && IsDistanceBetweenThingsOver(Me, target, 5.0f)) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
  if (!handle.IsPerformingScriptTask())
   handle.FollowThing(Game->GetHero(), 1.0f, true);
 }
 if (IsActiveThreadTerminating()) return;
 handle.ClearCommands();
 while (target.IsAlive()) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
  Game->GiveThingBestEnemyTarget(Me, target);
  while (reinterpret_cast<const CScriptThingView&>(target).Thing().IsAlive()) {
   Game->NewScriptFrame();
   if (IsActiveThreadTerminating()) return;
  }
  if (IsActiveThreadTerminating()) return;
  target.PImp = Game->GetRandomThingWithScriptName("HTE_FreedomFighter").PImp;
 }
 if (IsActiveThreadTerminating()) return;
 Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
}
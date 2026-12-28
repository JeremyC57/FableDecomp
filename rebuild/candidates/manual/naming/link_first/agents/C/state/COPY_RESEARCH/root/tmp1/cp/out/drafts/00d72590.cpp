// NScript::CQ_HangingTreeGoodScript::CHTG_Boss::Main() -- Hanging Tree (good) bandit boss: takes scripting control, waits until the hero is within 25 units, the quest's tracked thing is within 30 units or the quest reaches state 7, then looks up the boss exit point; if it exists walks there (re-issuing the move whenever the last one finished) until within 2 units and removes itself, otherwise just releases control
// Leaf: ?Main@CHTG_Boss@CQ_HangingTreeGoodScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D72590, length 784 bytes.
// Callees: the entity-script machinery of the landed CDyingVillager::Main 0x00D7F460 (CIsThingAlive predicate, SetPredicate
//   0x00F35B10, IsActiveThreadTerminating 0x00F35B30, scripted-thing handle 0x0099A380 / 0x00CD23B9 / 0x00CD2770 / 0x007E74D0,
//   ~CScriptThing 0x004AA840) plus MoveToPosition 0x007E72F0, IsPerformingScriptTask 0x007E7450, GetScriptThing 0x007E7490,
//   CScriptThing::operator= 0x008AB980, IsDistanceBetweenThingsUnder 0x00CBE2FF and IsDistanceFromThingToPositionOver
//   0x00CBE45C (both __fastcall); CScriptThing slots 6 GetPos and 75 IsAlive; GameCalls slots 7 NewScriptFrame,
//   8 StartScriptingEntity, 70 GetHero, 72 GetThingWithScriptName, 108 RemoveThing.
// Data: "HTG_BossExitPoint" 0x012D2988.
// Layout: Ego_r.pdb CHTG_Boss: CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18,
//   ExitPoint +0x1c. CQ_HangingTreeGoodScript (retail = Ego_r.pdb - 0x14): State +0x5c, tracked thing +0x68.
// Shape: ebx is shrink-wrapped (pushed only on the exit-point path); the exit position is copied into a local.
// Naming wave 35: identity reg 00d6f8bf "HTG_Boss" in 00d6f4b0; Alloc 00d724d0; vtable 012d296c slot 1; PDB ?Main@CHTG_Boss@CQ_HangingTreeGoodScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CHTG_Boss::Main (wave3/labels_alloc.tsv); PDB ?Main@CHTG_Boss@CQ_HangingTreeGoodScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CHTG_Boss@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic); outer stand-in CQ_HangingTreeGoodScript moved into NScript); same bytes. Also: global 0x01375748 respelled NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations.
// Model: shared headers only (CScriptThing, CEntityScriptBase, CGameScriptInterfaceBase, the CBaseObject-family handle with its implicit
//   destructor, CIsThingAlive). The implicit handle destructor makes the class table's ??_G 0x007E7520 and ~ 0x007E74D0 the home's bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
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
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }

namespace NScript {
class CQ_HangingTreeGoodScript {
public:
 unsigned char _pad[0x5c];
 long          State;                                // +0x5c
 unsigned char _pad60[0x68 - 0x60];
 CScriptThing  TrackedThing;                         // +0x68
public:
    class CHTG_Boss;                 // the entity class below (naming wave 35)
};
}
using NScript::CQ_HangingTreeGoodScript;
bool FABLE_FASTCALL IsDistanceFromThingToPositionOver(const CScriptThing& thing, const C3DVector& pos, float distance);   // 0x00CBE45C
namespace NScript {
class CQ_HangingTreeGoodScript::CHTG_Boss : public CEntityScriptBase {
public:
 virtual CScriptBase* GetParentScript() const;
 CQ_HangingTreeGoodScript* ParentClass;              // +0x14
 void* PMasterData;                                  // +0x18
 CScriptThing ExitPoint;                             // +0x1c
private:
    virtual void Main();                          // PDB ?Main@CHTG_Boss@CQ_HangingTreeGoodScript@NScript@@EAEXXZ
};
}
void NScript::CQ_HangingTreeGoodScript::CHTG_Boss::Main()
{
 SetPredicate(NScript::CIsThingAlive(Me));
 Game->NewScriptFrame();
 if (IsActiveThreadTerminating()) return;
 CScriptGameResourceObjectScriptedThingBase handle;
 if (handle.IsValid())
  handle.Release();
 while (!Game->StartScriptingEntity(Me, handle, SCRIPT_AI_PRIORITY_HIGHEST)) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 while (!IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 25.0f)
        && !IsDistanceBetweenThingsUnder(ParentClass->TrackedThing, Me, 30.0f)
        && ParentClass->State != 7) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 ExitPoint = Game->GetThingWithScriptName("HTG_BossExitPoint");
 if (ExitPoint.IsAlive()) {
  if (IsActiveThreadTerminating()) return;
  C3DVector pos = ExitPoint.GetPos();
  while (IsDistanceFromThingToPositionOver(handle.GetScriptThing(), pos, 2.0f)) {
   Game->NewScriptFrame();
   if (IsActiveThreadTerminating()) return;
   handle.MoveToPosition(pos, 0.0f, (EScriptEntityMoveType)1, false, true);
   while (handle.IsPerformingScriptTask()) {
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating()) return;
   }
   if (IsActiveThreadTerminating()) return;
  }
  if (IsActiveThreadTerminating()) return;
  Game->RemoveThing(Me, false, true);
 } else {
  if (IsActiveThreadTerminating()) return;
  if (handle.IsValid())
   handle.Release();
 }
}
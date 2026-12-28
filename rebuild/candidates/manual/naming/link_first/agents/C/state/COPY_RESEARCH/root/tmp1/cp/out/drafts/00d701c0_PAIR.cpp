// NScript::CQ_HangingTreeGoodScript::CHTG_FreedomFighter::Main() -- Hanging Tree (good) freedom fighter: until the bandits flee, turns on the hero (best enemy target) the first time the hero targets it; once the bandits flee it takes scripting control, walks to the nearest REGION_EXIT_POINT (re-issuing the move whenever the last one finished) until within 2 units, then fades out and dies
// Leaf: ?Main@CHTG_FreedomFighter@CQ_HangingTreeGoodScript@NScript@@EAEXXZ
// Inline-budget: #pragma inline_depth(0) -- round the ~CIsThingAlive definition only: Main expands it with ~CScriptThing 0x004AA840 called (0x00D701F6); without it Main has 848 bytes for 850. The former region over the end of Main is gone (it was not needed with the shared classes).
// Revisit: inline-depth -- byte-exact, but reached with #pragma inline_depth regions retail most likely never wrote; redo pragma-free once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D701C0, length 850 bytes (+ int3 padding).
// Callees: the entity-script machinery of the landed CDyingVillager::Main 0x00D7F460 (CIsThingAlive predicate, SetPredicate
//   0x00F35B10, IsActiveThreadTerminating 0x00F35B30, scripted-thing handle 0x0099A380 / 0x00CD23B9 / 0x00CD2770 / 0x007E74D0,
//   ~CScriptThing 0x004AA840) plus MoveToPosition 0x007E72F0, IsPerformingScriptTask 0x007E7450, GetScriptThing 0x007E7490,
//   ~CBaseClass 0x0099A2E0, operator delete 0x00BFE9BC, IsDistanceFromThingToPositionOver 0x00CBE45C and
//   FadeOutAndKillEntity 0x00CBE716 (both __fastcall); the thing impl's slots 6 GetPosition and 78 IsEqualTo; GameCalls
//   slots 7 NewScriptFrame, 8 StartScriptingEntity, 70 GetHero, 71 GetHeroTargetedThing, 81 GetNearestWithDefName,
//   451 GiveThingBestEnemyTarget.
// Data: "REGION_EXIT_POINT" 0x012CA510; CScriptThing::NullCoord 0x0143E8E0.
// Layout: Ego_r.pdb CHTG_FreedomFighter (32 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14,
//   PMasterData +0x18, NowAttackingHero +0x1c. CQ_HangingTreeGoodScript is retail = Ego_r.pdb - 0x14: BanditsFlee +0x57.
// Shape: shared retail classes throughout; plain inline ~CScriptThing: VC7.1 expands it at the GetHeroTargetedThing temporary and calls
//   0x004AA840 at every other site by itself (the GetScriptThing temporaries, the exit point at every exit). exitPoint.GetPos() is expanded
//   (CScriptThing::NullCoord 0x0143E8E0 or slot 6). The handle's destructor is implicit and called (0x007E74D0).
// Naming wave 35: identity reg 00d6f929 "HTG_FreedomFighter" in 00d6f4b0; Alloc 00d700e0; vtable 012d278c slot 1; PDB ?Main@CHTG_FreedomFighter@CQ_HangingTreeGoodScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CHTG_FreedomFighter::Main (wave3/labels_alloc.tsv); PDB ?Main@CHTG_FreedomFighter@CQ_HangingTreeGoodScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CHTG_FreedomFighter@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic); outer stand-in CQ_HangingTreeGoodScript moved into NScript); same bytes. Also: global 0x01375748 respelled NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations.
#include "fable_compiler.h"
void operator delete(void* p);                          // 0x00BFE9BC (MSVCR71)
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"                       // : CBaseClass, vtable 0x01238C8C, 79 slots, 0xc
inline CScriptThing::~CScriptThing() { }    // out of line 0x004AA840
inline bool CScriptThing::operator==(const CScriptThing& other) const { return PImp->IsEqualTo(*other.PImp); }
inline const C3DVector& CScriptThing::GetPos() const { const CScriptThing* imp = PImp.Data; if (imp == 0) return NullCoord; return imp->GetPos(); }   // text of 0x004AA980
#include "engine/CGameScriptInterface.h"
#include "engine/CIsThingAlive.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"   // vtable 0x0127094C; implicit destructor 0x007E74D0, ??_G 0x007E7520
#include "engine/CEntityScriptBase.h"
#define FABLE_RETAIL_CQ_PRISONRACESCRIPT_GUARD_PASS27  // declares IsDistanceFromThingToPositionOver 0x00CBE45C
#include "engine/fable_script_distance.h"
#include "engine/fable_script_fade.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST=0, SCRIPT_AI_PRIORITY_LOW=1, SCRIPT_AI_PRIORITY_MEDIUM=2, SCRIPT_AI_PRIORITY_HIGH=3, SCRIPT_AI_PRIORITY_HIGHEST=4 };
namespace NScript {
class CQ_HangingTreeGoodScript {
public:
 unsigned char _pad[0x57];
 bool          BanditsFlee;                          // +0x57
public:
    class CHTG_FreedomFighter;       // the entity class below (naming wave 35)
};
class CQ_HangingTreeGoodScript::CHTG_FreedomFighter : public CEntityScriptBase {
public:
 CQ_HangingTreeGoodScript* ParentClass;              // +0x14
 void* PMasterData;                                  // +0x18
 bool  NowAttackingHero;                             // +0x1c
private:
    virtual void Main();                          // PDB ?Main@CHTG_FreedomFighter@CQ_HangingTreeGoodScript@NScript@@EAEXXZ
    virtual void Init();
public:
    virtual CScriptBase* GetParentScript() const;
};
}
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
inline void NScript::CQ_HangingTreeGoodScript::CHTG_FreedomFighter::Main()
{
 SetPredicate(NScript::CIsThingAlive(Me));
 Game->NewScriptFrame();
 if (IsActiveThreadTerminating()) return;
 CScriptGameResourceObjectScriptedThingBase handle;
 while (!ParentClass->BanditsFlee && !NowAttackingHero) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
  if (Game->GetHeroTargetedThing() == Me) {
   if (IsActiveThreadTerminating()) return;
   Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
   NowAttackingHero = true;
  }
 }
 if (IsActiveThreadTerminating()) return;
 while (!ParentClass->BanditsFlee) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 if (handle.IsValid())
  handle.Release();
 while (!Game->StartScriptingEntity(Me, handle, (EScriptAIPriority)4)) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 CScriptThing exitPoint = Game->GetNearestWithDefName(Me, "REGION_EXIT_POINT");
 {
 C3DVector pos = exitPoint.GetPos();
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
 }
 if (IsActiveThreadTerminating()) return;
 FadeOutAndKillEntity(Me, 0.5f, true, true);
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CQ_HangingTreeGoodScript::CHTG_FreedomFighter& other) { return new NScript::CQ_HangingTreeGoodScript::CHTG_FreedomFighter(other); }
}

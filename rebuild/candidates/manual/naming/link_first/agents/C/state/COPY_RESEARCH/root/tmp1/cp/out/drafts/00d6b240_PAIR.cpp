// NScript::CQ_HangingTreeEvilScript::CHTE_Audience::Main() -- Hanging Tree (evil) audience member: takes scripting control, looks up its left/right audience points, waits for the quest to reach state 6 and then for the audience to leg it, retakes control and walks to the party spawn point, removing itself once within 4 units
// Leaf: ?Main@CHTE_Audience@CQ_HangingTreeEvilScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D6B240, length 800 bytes (+ int3 padding).
// Callees: the entity-script machinery of the landed CDyingVillager::Main 0x00D7F460 (CIsThingAlive predicate, SetPredicate
//   0x00F35B10, IsActiveThreadTerminating 0x00F35B30, scripted-thing handle 0x0099A380 / 0x00CD23B9 / 0x00CD2770 / 0x007E74D0,
//   ~CScriptThing 0x004AA840) plus IsPerformingScriptTask 0x007E7450, MoveToPosition 0x007E72F0 and IsDistanceBetweenThingsUnder
//   0x00CBE2FF (__fastcall); GameCalls slots 7 NewScriptFrame, 8 StartScriptingEntity, 72 GetThingWithScriptName,
//   108 RemoveThing.
// Data: "HTE_AudienceLeftPoint" 0x012D22A0, "HTE_AudienceRightPoint" 0x012D2288, "HTE_PartySpawnPoint" 0x012D2274; the zero
//   vector 0x0143E8E0.
// Layout: Ego_r.pdb CHTE_Audience (40 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18,
//   ChopBlockMarker +0x1c. CQ_HangingTreeEvilScript is retail = Ego_r.pdb - 0x14: AudienceLeggit +0x57, HTE_State +0x60.
// Shape: the two looked-up audience points are held (and destroyed at every later exit) but not otherwise used; the
//   final walk is a plain `while (!IsActiveThreadTerminating()) { ...; Game->NewScriptFrame(); }`.
// Naming wave 35: identity reg 00d697af "HTE_Audience" in 00d69480; Alloc 00d6b180; vtable 012d2258 slot 1; PDB ?Main@CHTE_Audience@CQ_HangingTreeEvilScript@NScript@@; refs=1; was under-qualified CHTE_Audience::Main (wave3/labels_alloc.tsv); PDB ?Main@CHTE_Audience@CQ_HangingTreeEvilScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CHTE_Audience@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic); outer stand-in CQ_HangingTreeEvilScript moved into NScript); same bytes. Also: global 0x01375748 respelled NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations.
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
#include "engine/fable_script_animation_defaults.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST = 0, SCRIPT_AI_PRIORITY_LOW = 1, SCRIPT_AI_PRIORITY_MEDIUM = 2, SCRIPT_AI_PRIORITY_HIGH = 3, SCRIPT_AI_PRIORITY_HIGHEST = 4 };
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
inline const C3DVector& CScriptThing::GetPos() const { if (PImp.IsNull()) return NullCoord; return PImp->GetPos(); }   // slot 6, 0x0143E8E0

namespace NScript {
class CQ_HangingTreeEvilScript {
public:
 unsigned char _pad[0x57];
 bool          AudienceLeggit;                       // +0x57
 unsigned char _pad58[0x60 - 0x58];
 long          HTE_State;                            // +0x60
public:
    class CHTE_Audience;             // the entity class below (naming wave 35)
};
}
using NScript::CQ_HangingTreeEvilScript;

namespace NScript {
class CQ_HangingTreeEvilScript::CHTE_Audience : public CEntityScriptBase {
public:
 virtual CScriptBase* GetParentScript() const;
 CQ_HangingTreeEvilScript* ParentClass;              // +0x14
 void* PMasterData;                                  // +0x18
 CScriptThing ChopBlockMarker;                       // +0x1c
private:
    virtual void Main();                          // PDB ?Main@CHTE_Audience@CQ_HangingTreeEvilScript@NScript@@EAEXXZ
};
}
void NScript::CQ_HangingTreeEvilScript::CHTE_Audience::Main()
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
 CScriptThing leftPoint = Game->GetThingWithScriptName("HTE_AudienceLeftPoint");
 CScriptThing rightPoint = Game->GetThingWithScriptName("HTE_AudienceRightPoint");
 while (ParentClass->HTE_State != 6) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 if (handle.IsValid())
  handle.Release();
 while (!ParentClass->AudienceLeggit) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 if (handle.IsValid())
  handle.Release();
 while (!Game->StartScriptingEntity(Me, handle, SCRIPT_AI_PRIORITY_HIGHEST)) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 CScriptThing spawnPoint = Game->GetThingWithScriptName("HTE_PartySpawnPoint");
 while (!IsActiveThreadTerminating()) {
  if (!handle.IsPerformingScriptTask()) {
   if (IsActiveThreadTerminating()) return;
   handle.MoveToPosition(spawnPoint.GetPos(), 0.0f, (EScriptEntityMoveType)1, false, true);
  }
  if (IsDistanceBetweenThingsUnder(Me, spawnPoint, 4.0f)) {
   if (IsActiveThreadTerminating()) return;
   Game->RemoveThing(Me, false, true);
  }
  Game->NewScriptFrame();
 }
}

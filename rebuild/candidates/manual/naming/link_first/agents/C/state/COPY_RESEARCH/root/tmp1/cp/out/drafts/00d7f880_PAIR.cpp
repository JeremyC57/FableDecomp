// NScript::CQ_HeroSoulsArenaScript::CHSA_ScreamingVillager::Main() -- Hero Souls arena screaming villager: takes scripting control, waits for the hero within 50 units, turns scared and runs to the RunAwayMarker, then fades out and dies
// Leaf: ?Main@CHSA_ScreamingVillager@CQ_HeroSoulsArenaScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D7F880, length 560 bytes (+ int3 padding).
// Callees: the entity-script machinery of the landed CDyingVillager::Main 0x00D7F460 (CIsThingAlive predicate, SetPredicate
//   0x00F35B10, IsActiveThreadTerminating 0x00F35B30, scripted-thing handle 0x0099A380 / 0x00CD23B9 / 0x00CD2770 / 0x007E74D0,
//   ~CScriptThing 0x004AA840) plus IsPerformingScriptTask 0x007E7450, MoveToPosition 0x007E72F0, IsDistanceBetweenThingsUnder
//   0x00CBE2FF and FadeOutAndKillEntity 0x00CBE716 (both __fastcall); GameCalls slots 7 NewScriptFrame, 8 StartScriptingEntity,
//   70 GetHero, 72 GetThingWithScriptName, 496 EntitySetAsScared.
// Data: "RunAwayMarker" 0x012D3FD0; the script def 0x0143E90C (+0xe4c WomanFadeTime, as in the landed CFleeingWoman::Main
//   0x00E0F4E0); the zero vector 0x0143E8E0.
// Layout: Ego_r.pdb CHSA_ScreamingVillager (28 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14,
//   PMasterData +0x18.
// Shape: the run loop is the landed CFleeingWoman one: `if (!IsActiveThreadTerminating()) { for (;;) { ... } }` with the
//   marker position read through the inline null-checked impl call (`!Data ? g_ZeroVector : Data->GetPosition()`).
// Naming wave 35: identity reg 00d7cccd "HSA_ScreamingVillager" in 00d7c890; Alloc 00d7f7b0; vtable 012d3fb4 slot 1; PDB ?Main@CHSA_ScreamingVillager@CQ_HeroSoulsArenaScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CHSA_ScreamingVillager::Main (wave3/labels_alloc.tsv); PDB ?Main@CHSA_ScreamingVillager@CQ_HeroSoulsArenaScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CHSA_ScreamingVillager@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic)); same bytes. Also: global 0x01375748 respelled NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations.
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
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"          // pGlobalScriptDef 0x0143E90C
#include "engine/fable_script_fade.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST = 0, SCRIPT_AI_PRIORITY_LOW = 1, SCRIPT_AI_PRIORITY_MEDIUM = 2, SCRIPT_AI_PRIORITY_HIGH = 3, SCRIPT_AI_PRIORITY_HIGHEST = 4 };
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
inline const C3DVector& CScriptThing::GetPos() const { if (PImp.IsNull()) return NullCoord; return PImp->GetPos(); }   // slot 6, 0x0143E8E0

namespace NScript {
class CQ_HeroSoulsArenaScript {    // the PDB owner script; only its nested entity class is modelled here
public:
    class CHSA_ScreamingVillager;
};
}
using NScript::CQ_HeroSoulsArenaScript;
namespace NScript {
class CQ_HeroSoulsArenaScript::CHSA_ScreamingVillager : public CEntityScriptBase {
public:
 virtual CScriptBase* GetParentScript() const;
 void* ParentClass;                                  // +0x14 CQ_HeroSoulsArenaScript*
 void* PMasterData;                                  // +0x18
private:
    virtual void Main();                          // PDB ?Main@CHSA_ScreamingVillager@CQ_HeroSoulsArenaScript@NScript@@EAEXXZ
};
}
void NScript::CQ_HeroSoulsArenaScript::CHSA_ScreamingVillager::Main()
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
 while (!IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 50.0f)) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 CScriptThing marker = Game->GetThingWithScriptName("RunAwayMarker");
 Game->EntitySetAsScared(Me, true);
 if (!IsActiveThreadTerminating()) {
  for (;;) {
   if (!handle.IsPerformingScriptTask()) {
    if (IsActiveThreadTerminating()) return;
    handle.MoveToPosition(marker.GetPos(), 1.0f, (EScriptEntityMoveType)1, false, true);
   }
   if (IsDistanceBetweenThingsUnder(Me, marker, 2.0f))
    break;
   Game->NewScriptFrame();
   if (IsActiveThreadTerminating()) return;
  }
  if (IsActiveThreadTerminating()) return;
  FadeOutAndKillEntity(Me, pGlobalScriptDef->WB_ScreamingVillagerFadeOutTime, true, true);
 }
}

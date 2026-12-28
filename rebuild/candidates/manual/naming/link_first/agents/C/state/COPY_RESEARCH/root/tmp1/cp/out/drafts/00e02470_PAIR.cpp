// NScript::CQ_TraderEscortScript::CFleshEatingBalverine::Main() -- trader-escort balverine at its dinner: once the quest has shown the balverine, take scripting control and munch on BalverineDinner (which plays EATEN_BY_BALVERINE) until the hero comes within 25 units (finish the current task, then leave) or hits it; then leap straight up, count it and remove itself
// Leaf: ?Main@CFleshEatingBalverine@CQ_TraderEscortScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E02470, 1022 bytes (+ int3 padding). First of the two catalog rows named CFleshEatingBalverine::Main
//   (the second is 0x00E02950); the catalog's 1024-byte row length includes 2 bytes of padding.
// Callees: CIsThingAlive predicate (vtable 0x012C32F0, CScriptThing copy 0x004ABE90 / dtor 0x004AA840), SetPredicate 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, the scripted-thing handle (CBaseObject ctor 0x0099A380, IsValid 0x00CD23B9,
//   Release 0x00CD2770, PlayAnimation 0x007E73D0, PlayCombatAnimation 0x007E73E0, IsPerformingScriptTask 0x007E7450, dtor
//   0x007E74D0), IsDistanceBetweenThingsUnder 0x00CBE2FF (__fastcall), CCharString 0x0099EBF0 / 0x0099EAE0, the
//   animation-default bool 0x01375748; GameCalls slots 7 NewScriptFrame, 8 StartScriptingEntity, 70 GetHero, 72
//   GetThingWithScriptName, 108 RemoveThing, 487 EntityPlayObjectAnimation; CScriptThing slots 21 MsgIsHitBy (+0x54),
//   41 MsgIsHitBySpecialAbilityFrom (+0xa4), 42 MsgIsHitByAnySpecialAbilityFrom (+0xa8).
//   Strings "BalverineDinner" 0x012DF54C, "ST_MUNCH" 0x012DF540, "EATEN_BY_BALVERINE" 0x012DF52C, "SCRIPT_NAME_HERO" 0x0125D1C8,
//   "LEAP_STRAIGHT_UP" 0x012DF518.
// Layout: entity-script model of the landed CDrinkingHobbe::Main 0x00D9BF60 (GameCalls interface copied from it). CFleshEatingBalverine
//   (Ego_r.pdb, 28 bytes): ParentClass +0x14, PMasterData +0x18; CQ_TraderEscortScript retail +0x4C / +0x70 = PDB +0x60
//   BalverinesToSurpriseHeroNeeded / +0x84 ShownBalverine (the usual quest-script base delta 0x14).
// Shape: generated script code; the hit test's CCharString temporaries are conditional (flag word in ebx) and its result byte
//   is stored before they are destroyed.
// Naming wave 35: identity reg 00e00e65 "FleshEatingBalverine" in 00e00db0; Alloc 00e02390; vtable 012df4fc slot 1; PDB ?Main@CFleshEatingBalverine@CQ_TraderEscortScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); replaces NScript::CQ_TraderEscortScript::CInfectedBalverine::Main: current name also held by 00e02950; CQ_TraderEscortScript::CInfectedBalverine::Main is at 00e02950 (its own vtable slot) (wave3/labels_alloc.tsv); PDB ?Main@CFleshEatingBalverine@CQ_TraderEscortScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CInfectedBalverine@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic); class CInfectedBalverine renamed CFleshEatingBalverine; outer stand-in CQ_TraderEscortScript moved into NScript); same bytes. Also: global 0x01375748 respelled NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations.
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
#include "engine/EHeroAbility.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST = 0, SCRIPT_AI_PRIORITY_LOW = 1, SCRIPT_AI_PRIORITY_MEDIUM = 2, SCRIPT_AI_PRIORITY_HIGH = 3, SCRIPT_AI_PRIORITY_HIGHEST = 4 };
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }

namespace NScript {
class CQ_TraderEscortScript {
public:
 unsigned char BaseState[0x4c];
 long BalverinesToSurpriseHeroNeeded;               // +0x4C (PDB +0x60)
 unsigned char _pad50[0x70 - 0x50];
 bool ShownBalverine;                               // +0x70 (PDB +0x84)
public:
    class CFleshEatingBalverine;     // the entity class below (naming wave 35)
};
}
using NScript::CQ_TraderEscortScript;

namespace NScript {
class CQ_TraderEscortScript::CFleshEatingBalverine : public CEntityScriptBase {
public:
 virtual CScriptBase* GetParentScript() const;
 CQ_TraderEscortScript* ParentClass;                // +0x14
 void* PMasterData;                                 // +0x18
private:
    virtual void Main();                          // PDB ?Main@CFleshEatingBalverine@CQ_TraderEscortScript@NScript@@EAEXXZ
};
}
void NScript::CQ_TraderEscortScript::CFleshEatingBalverine::Main()
{
 SetPredicate(NScript::CIsThingAlive(Me));
 Game->NewScriptFrame();
 if (IsActiveThreadTerminating()) return;
 while (!ParentClass->ShownBalverine) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 CScriptGameResourceObjectScriptedThingBase handle;
 if (handle.IsValid())
  handle.Release();
 while (!Game->StartScriptingEntity(Me, handle, SCRIPT_AI_PRIORITY_HIGHEST)) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 bool heroNear = false;
 bool leave = false;
 CScriptThing dinner = Game->GetThingWithScriptName("BalverineDinner");
 while (!leave) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
  if (!heroNear) {
   if (!handle.IsPerformingScriptTask()) {
    if (IsActiveThreadTerminating()) return;
    handle.PlayAnimation("ST_MUNCH", false, false, false, true, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
    Game->EntityPlayObjectAnimation(dinner, "EATEN_BY_BALVERINE", false);
   }
   if (IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 25.0f)) {
    if (IsActiveThreadTerminating()) return;
    heroNear = true;
    while (handle.IsPerformingScriptTask()) {
     Game->NewScriptFrame();
     if (IsActiveThreadTerminating()) return;
    }
    if (IsActiveThreadTerminating()) return;
    leave = true;
   }
  }
  if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
   if (IsActiveThreadTerminating()) return;
   break;
  }
 }
 if (IsActiveThreadTerminating()) return;
 handle.PlayCombatAnimation("LEAP_STRAIGHT_UP", true, false, false, true, false, false);
 while (handle.IsPerformingScriptTask()) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 ParentClass->BalverinesToSurpriseHeroNeeded++;
 Game->RemoveThing(Me, false, true);
}

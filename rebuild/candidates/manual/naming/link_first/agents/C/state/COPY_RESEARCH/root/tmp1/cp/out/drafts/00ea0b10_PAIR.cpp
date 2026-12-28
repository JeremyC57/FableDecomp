// NScript::CV_KnotholeGladeGatesScript::CKGG_SurpriseBalverine::Main() -- Knothole Glade surprise balverine: takes scripting control, persists, faces WB_DeadVillager and loops a munch until the hero is within 5 units, hits it (a hero special ability other than 14 counts) or the 8-unit timer (armed once the balverine is on screen and the hero within 10) runs out; then attacks the hero if still alive and idles, or flags FirstBalvDead
// Leaf: ?Main@CKGG_SurpriseBalverine@CV_KnotholeGladeGatesScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EA0B10, 997 bytes (+ int3 padding).
// Callees: CIsThingAlive predicate (vtable 0x012C32F0, CScriptThing copy 0x004ABE90, its destructor out of line in this module
//   0x00E241B0), SetPredicate 0x00F35B10, IsActiveThreadTerminating 0x00F35B30, the scripted-thing handle (CBaseObject ctor
//   0x0099A380, IsValid 0x00CD23B9, Release 0x00CD2770, PlayLoopingAnimation 0x007E73F0, ClearAllActionsIncludingLooping-
//   Animations 0x007E7410, dtor 0x007E74D0), CTimer (inline ctor RegisterTimer 87, dtor out-of-line copy 0x00CD4470, SetTimer 89,
//   GetTimer 90 on pDSTGame 0x0143E8F8), IsDistanceBetweenThingsUnder 0x00CBE2FF (__fastcall), CCharString
//   0x0099EBF0 / 0x0099EAE0, CScriptThing dtor 0x004AA840, the animation-default bool 0x01375748; CGameScriptInterface slots 7, 8, 70
//   GetHero, 72 GetThingWithScriptName, 421 IsCameraPosOnScreen, 451 GiveThingBestEnemyTarget, 475
//   EntitySetFacingAngleTowardsThing, 477 SetThingPersistent; CScriptThing slots 6 GetPos, 21 MsgIsHitBy, 41
//   MsgIsHitBySpecialAbilityFrom, 42 MsgIsHitByAnySpecialAbilityFrom, 75 IsAlive (virtual call on Me).
//   Strings "WB_DeadVillager" 0x012EDB78, "ST_MUNCH" 0x012DF540, "SCRIPT_NAME_HERO" 0x0125D1C8.
// Layout: entity-script model of the landed CDrinkingHobbe::Main 0x00D9BF60. CKGG_SurpriseBalverine
//   (Ego_r.pdb, 28 bytes): ParentClass +0x14, PMasterData +0x18; CV_KnotholeGladeGatesScript::FirstBalvDead PDB +0x7c = retail +0x68.
// Shape: generated script code; the loop condition's CCharString temporaries are conditional (flag word in ebx) and its result
//   byte is stored before they are destroyed.
// Model (2026-12-23, kit B_CTIMER_1): the timer goes through the one global interface pointer pDSTGame, a CGameScriptInterfaceBase*, so its constructor and destructor equal their homes 0x00CD4450 and 0x00CD4470.
//   The interface, the script-thing classes, the entity base and CCharString come from their shared headers (were row-local models: struct GameCalls with 845 slots, and others). Main has its PDB owner; was ?Main@CKGG_SurpriseBalverine@@QAEXXZ.
#include "fable_compiler.h"
#include "engine/C3DVector.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"                      // vtable 0x01238C8C
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)
#include "engine/CScriptGameResourceObjectBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CEntityScriptBase.h"                 // vtable 0x012C3224; Game +0x04, Me +0x08
extern CGameScriptInterfaceBase* pDSTGame;            // 0x0143E8F8
// CTimer: the retail model from engine/CTimer.h (Ego_r.pdb CTimer {long TimerIndex}, 0x4; the setter is the retail
//   operator=(long), Ego_r 0x00CCE720). Bodies the row expands inline follow the include.
#include "engine/CTimer.h"
inline CScriptThing::~CScriptThing() { }   // 0x004AA840
inline CTimer::CTimer() { TimerIndex = pDSTGame->RegisterTimer(); }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
FABLE_FORCEINLINE long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
namespace NGlobalConsole { extern bool GDefaultToUsingPhysicsInCutsceneAnimations; }   // 0x01375748 ?GDefaultToUsingPhysicsInCutsceneAnimations@NGlobalConsole@@3_NA (established spelling; naming wave 35d: was NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations)
namespace NScript {
class CV_KnotholeGladeGatesScript {
public:
    unsigned char BaseState[0x68];
    bool FirstBalvDead;                                // +0x68 (PDB +0x7c)
    class CKGG_SurpriseBalverine;
};
class CV_KnotholeGladeGatesScript::CKGG_SurpriseBalverine : public CEntityScriptBase {
public:
    CV_KnotholeGladeGatesScript* ParentClass;          // +0x14
    void* PMasterData;                                 // +0x18
private:
    virtual void Main();                               // slot 1
    virtual void Init();
    virtual void OnPredicateFail();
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
// Fidelity: scaffolding, not retail. In Fable.exe's object other scripts used these classes before this function; here this helper does.
namespace {
void UseTimer() { CTimer object; }
}
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
inline void NScript::CV_KnotholeGladeGatesScript::CKGG_SurpriseBalverine::Main()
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
 if (IsActiveThreadTerminating()) return;
 CScriptGameResourceObjectScriptedThingBase handle;
 if (handle.IsValid())
  handle.Release();
 while (!Game->StartScriptingEntity(Me, handle, (EScriptAIPriority)4)) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 Game->SetThingPersistent(Me, true);
 bool timerSet = false;
 CTimer timer;
 Game->EntitySetFacingAngleTowardsThing(Me, Game->GetThingWithScriptName("WB_DeadVillager"), false);
 handle.PlayLoopingAnimation("ST_MUNCH", -1, false, false, false, true, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
 while (!IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 5.0f) && !Me.MsgIsHitBy("SCRIPT_NAME_HERO") && (!Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") || Me.MsgIsHitBySpecialAbilityFrom((EHeroAbility)14, "SCRIPT_NAME_HERO")) && (!timerSet || timer.GetTime() > 0)) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
  if (!timerSet) {
   if (IsActiveThreadTerminating()) return;
   if (Game->IsCameraPosOnScreen(Me.GetPos()) && IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 10.0f)) {
    if (IsActiveThreadTerminating()) return;
    timerSet = true;
    timer = 8;
   }
  }
 }
 if (IsActiveThreadTerminating()) return;
 Game->NewScriptFrame();
 if (IsActiveThreadTerminating()) return;
 handle.ClearAllActionsIncludingLoopingAnimations();
 if (Me.IsAlive()) {
  if (IsActiveThreadTerminating()) return;
  Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
  if (handle.IsValid())
   handle.Release();
  do {
   Game->NewScriptFrame();
  } while (!IsActiveThreadTerminating());
 } else {
  if (IsActiveThreadTerminating()) return;
  ParentClass->FirstBalvDead = true;
 }
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CV_KnotholeGladeGatesScript::CKGG_SurpriseBalverine& other) { return new NScript::CV_KnotholeGladeGatesScript::CKGG_SurpriseBalverine(other); }
}

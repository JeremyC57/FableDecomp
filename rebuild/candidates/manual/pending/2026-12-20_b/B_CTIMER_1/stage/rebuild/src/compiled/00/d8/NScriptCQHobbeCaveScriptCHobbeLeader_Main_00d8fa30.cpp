// NScript::CQ_HobbeCaveScript::CHobbeLeader::Main() -- Hobbe cave leader: takes scripting control, waits until it notices the hero, sounds the HOBBE_ALARM_CALL once for the cave (KingGruntedOrders), waits up to an 8-unit script timer or until hit, then attacks the hero and idles until terminated
// Leaf: ?Main@CHobbeLeader@CQ_HobbeCaveScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D8FA30, 576 bytes (+ int3 padding).
// Callees: CIsThingAlive predicate (vtable 0x012C32F0, CScriptThing copy 0x004ABE90 / dtor 0x004AA840), SetPredicate 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, the scripted-thing handle (CBaseObject ctor 0x0099A380, IsValid 0x00CD23B9,
//   Release 0x00CD2770, dtor 0x007E74D0, vtable 0x0127094C), CTimer ctor 0x00CD4450 / dtor 0x00CD4470 with SetTimer 89 /
//   GetTimer 90 on pDSTGame 0x0143E8F8, CCharString 0x0099EBF0 / 0x0099EAE0; CGameScriptInterface slots 7 NewScriptFrame,
//   8 StartScriptingEntity, 70 GetHero, 451 GiveThingBestEnemyTarget, 689 PlayCriteriaSoundOnThing; CScriptThing slots 16
//   IsAwareOfHero (+0x40) and 21 MsgIsHitBy (+0x54). Strings "HOBBE_ALARM_CALL" 0x012D59D0, "" 0x0122D70E.
// Layout: entity-script model of the landed CDrinkingHobbe::Main 0x00D9BF60. CHobbeLeader
//   (Ego_r.pdb, 28 bytes): ParentClass +0x14, PMasterData +0x18; CQ_HobbeCaveScript::KingGruntedOrders PDB +0x74 = retail +0x60
//   (quest-script base 0x14 smaller). The CTimer model is the landed CTimer::CTimer 0x00CD4450 (TimerIndex +0).
// Shape: generated script code (`if (IsActiveThreadTerminating()) return;` after every statement). CTimer keeps INLINE ctor/dtor
//   bodies: VC7.1 calls their out-of-line copies here yet, seeing the bodies, caches TimerIndex in ebp across the loop (a
//   declared-only ctor forces a reload; a named index local loads via eax). SetTime/GetTime are __forceinline.
// Model (2026-12-23, kit B_CTIMER_1): the timer goes through the one global interface pointer pDSTGame, a CGameScriptInterfaceBase*, so its constructor and destructor equal their homes 0x00CD4450 and 0x00CD4470.
//   The interface, the script-thing classes, the entity base and CCharString come from their shared headers (were row-local models: struct GameCalls with 845 slots, and others). Main has its PDB owner; was ?Main@CHobbeLeader@@QAEXXZ.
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
FABLE_FORCEINLINE NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& t) : Thing(t) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
#include "engine/CGameScriptInterface.h"
#include "engine/CEntityScriptBase.h"                 // vtable 0x012C3224; Game +0x04, Me +0x08
extern CGameScriptInterfaceBase* pDSTGame;            // 0x0143E8F8
// CTimer: the retail model from engine/CTimer.h (Ego_r.pdb CTimer {long TimerIndex}, 0x4; the setter is the retail
//   operator=(long), Ego_r 0x00CCE720). Bodies the row expands inline follow the include.
#include "engine/CTimer.h"
inline CTimer::CTimer() { TimerIndex = pDSTGame->RegisterTimer(); }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
FABLE_FORCEINLINE long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
namespace NScript {
class CQ_HobbeCaveScript {
public:
    unsigned char BaseState[0x60];
    bool KingGruntedOrders;                            // +0x60 (PDB +0x74)
    class CHobbeLeader;
};
class CQ_HobbeCaveScript::CHobbeLeader : public CEntityScriptBase {
public:
    CQ_HobbeCaveScript* ParentClass;                   // +0x14
    void* PMasterData;                                 // +0x18
private:
    virtual void Main();                               // slot 1
};
}
void NScript::CQ_HobbeCaveScript::CHobbeLeader::Main()
{
 SetPredicate(CIsThingAlive(Me));
 Game->NewScriptFrame();
 if (IsActiveThreadTerminating()) return;
 CScriptGameResourceObjectScriptedThingBase handle;
 if (handle.IsValid())
  handle.Release();
 while (!Game->StartScriptingEntity(Me, handle, (EScriptAIPriority)3)) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 while (!Me.IsAwareOfHero()) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 if (!ParentClass->KingGruntedOrders) {
  if (IsActiveThreadTerminating()) return;
  Game->PlayCriteriaSoundOnThing(Me, "HOBBE_ALARM_CALL");
  ParentClass->KingGruntedOrders = true;
 }
 CTimer timer;
 timer = 8;
 while (timer.GetTime() > 0) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
  if (Me.MsgIsHitBy("")) {
   if (IsActiveThreadTerminating()) return;
   break;
  }
 }
 if (IsActiveThreadTerminating()) return;
 Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
 handle.Release();
 do {
  Game->NewScriptFrame();
 } while (!IsActiveThreadTerminating());
}
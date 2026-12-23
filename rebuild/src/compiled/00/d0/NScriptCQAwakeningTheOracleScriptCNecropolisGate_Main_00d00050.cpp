// NScript::CQ_AwakeningTheOracleScript::CNecropolisGate::Main() -- Necropolis gate guard: until the opening cutscene has played, warns the hero (a conversation line, re-armed by a 15-second timer) whenever he comes within 10 units; then, unless the opening Necropolis cutscene has already played, waits for the hero within 20 units of CUTSCENE_TRIGGER, removes the guard, plays the side- or front-entry intro cutscene (whichever entry the hero is nearer), teleports him to NorthernWastes2HSP, and idles
// Leaf: ?Main@CNecropolisGate@CQ_AwakeningTheOracleScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line). Also: the engine/CCountedPointer.h include moved up to the header include (the header needs it first); the local's flattened PImp_Data / PImp_Info reads are the header's by-value PImp (CCountedPointer<CScriptThing>) .Data / .Info (+0x04 / +0x08).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D00050, 1002 bytes (+ int3 padding).
// Callees: CTimer (inline ctor RegisterTimer 87 / dtor DeregisterTimer 88, out-of-line copy 0x00CD4470, SetTimer 89, GetTimer
//   90) on pDSTGame 0x0143E8F8, CCharString 0x0099EBF0 / 0x0099EAE0, CScriptThing dtor 0x004AA840,
//   IsActiveThreadTerminating 0x00F35B30, IsDistanceBetweenThingsUnder 0x00CBE2FF and GetDistanceBetweenThings
//   0x00CBE512 (__fastcall), CQ_AwakeningTheOracleScript::PlayCutscene(CCharString, bool) 0x00CFF9A0 (label
//   "Main_InitializeHeroMorphComponents" is wrong); CGameScriptInterface slots 7 NewScriptFrame, 70 GetHero, 72 GetThingWithScriptName,
//   108 RemoveThing, 364 AddNewConversation, 365 AddPersonToConversation, 366 AddLineToConversation, 472 EntityTeleportToThing.
// Data: "PretendGuard" 0x012C7A88, "TEXT_QST_B03_NECROPOLIS_BLOCKED" 0x012C82A8, "CUTSCENE_TRIGGER" 0x012C8294, "SIDE_ENTRY"
//   0x012C8288, "FRONT_ENTRY" 0x012C827C, "CS_ORACLE_NECROPOLIS_INTRO_OUTSIDE_SIDE" 0x012C8254,
//   "CS_ORACLE_NECROPOLIS_INTRO_OUTSIDE_FRONT" 0x012C8228, "NorthernWastes2HSP" 0x012C8214.
// Layout: entity-script model of the landed CHobbeLarder::Main 0x00D8F6D0. CNecropolisGate
//   (Ego_r.pdb, 28 bytes): ParentClass +0x14; CQ_AwakeningTheOracleScript is retail = Ego_r.pdb - 0x14: PlayedOpeningCS +0x49
//   (PDB +0x5d), PlayedOpeningNecroCS +0x65 (PDB +0x79).
// Model (2026-12-23, kit B_CTIMER_1): the timer goes through the one global interface pointer pDSTGame, a CGameScriptInterfaceBase*, so its constructor and destructor equal their homes 0x00CD4450 and 0x00CD4470.
//   The interface, the script-thing classes, the entity base and CCharString come from their shared headers (were row-local models: struct GameCalls with 845 slots, and others). Main has its PDB owner; was ?Main@CNecropolisGate@@QAEXXZ.
#include "fable_compiler.h"
#include "engine/C3DVector.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"                      // vtable 0x01238C8C
#include "engine/CGameScriptInterface.h"
#include "engine/CEntityScriptBase.h"                 // vtable 0x012C3224; Game +0x04, Me +0x08
extern CGameScriptInterfaceBase* pDSTGame;            // 0x0143E8F8
// CTimer: the retail model from engine/CTimer.h (Ego_r.pdb CTimer {long TimerIndex}, 0x4; the setter is the retail
//   operator=(long), Ego_r 0x00CCE720). Bodies the row expands inline follow the include.
#include "engine/CTimer.h"
inline CTimer::CTimer() { TimerIndex = pDSTGame->RegisterTimer(); }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
inline CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
inline long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
float __fastcall GetDistanceBetweenThings(const CScriptThing& a, const CScriptThing& b);              // 0x00CBE512
namespace NScript {
class CQ_AwakeningTheOracleScript {
public:
    unsigned char BaseState[0x49];
    bool PlayedOpeningCS;                              // +0x49 (PDB +0x5d)
    unsigned char _pad4a[0x65 - 0x4a];
    bool PlayedOpeningNecroCS;                         // +0x65 (PDB +0x79)
    void PlayCutscene(CCharString name, bool wait);    // 0x00CFF9A0
    class CNecropolisGate;
};
class CQ_AwakeningTheOracleScript::CNecropolisGate : public CEntityScriptBase {
public:
    CQ_AwakeningTheOracleScript* ParentClass;          // +0x14
    void* PMasterData;                                 // +0x18
private:
    virtual void Main();                               // slot 1
};
}
void NScript::CQ_AwakeningTheOracleScript::CNecropolisGate::Main()
{
 CTimer timer;
 CScriptThing guard = Game->GetThingWithScriptName("PretendGuard");
 while (!ParentClass->PlayedOpeningCS) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
  if (timer.GetTime() == 0 && IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 10.0f)) {
   if (IsActiveThreadTerminating()) return;
   long conversation = Game->AddNewConversation(guard, false, false);
   Game->AddPersonToConversation(conversation, Game->GetHero());
   Game->AddLineToConversation(conversation, "TEXT_QST_B03_NECROPOLIS_BLOCKED", false, guard, Game->GetHero());
   timer = 15;
  }
 }
 if (IsActiveThreadTerminating()) return;
 if (!ParentClass->PlayedOpeningNecroCS) {
  if (IsActiveThreadTerminating()) return;
  CScriptThing trigger = Game->GetThingWithScriptName("CUTSCENE_TRIGGER");
  while (!IsDistanceBetweenThingsUnder(trigger, Game->GetHero(), 20.0f)) {
   Game->NewScriptFrame();
   if (IsActiveThreadTerminating()) return;
  }
  if (IsActiveThreadTerminating()) return;
  Game->RemoveThing(guard, false, true);
  bool sideEntry = GetDistanceBetweenThings(Game->GetHero(), Game->GetThingWithScriptName("SIDE_ENTRY"))
                 < GetDistanceBetweenThings(Game->GetHero(), Game->GetThingWithScriptName("FRONT_ENTRY"));
  if (sideEntry) {
   if (IsActiveThreadTerminating()) return;
   ParentClass->PlayCutscene("CS_ORACLE_NECROPOLIS_INTRO_OUTSIDE_SIDE", true);
  }
  else {
   if (IsActiveThreadTerminating()) return;
   ParentClass->PlayCutscene("CS_ORACLE_NECROPOLIS_INTRO_OUTSIDE_FRONT", true);
  }
  ParentClass->PlayedOpeningNecroCS = true;
  Game->EntityTeleportToThing(Game->GetHero(), Game->GetThingWithScriptName("NorthernWastes2HSP"), false);
 }
 while (true) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
}
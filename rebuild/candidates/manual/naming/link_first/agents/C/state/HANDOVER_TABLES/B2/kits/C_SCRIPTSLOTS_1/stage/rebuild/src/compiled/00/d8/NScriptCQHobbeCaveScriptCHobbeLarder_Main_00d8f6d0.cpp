// NScript::CQ_HobbeCaveScript::CHobbeLarder::Main() -- Hobbe cave larder hobbe: takes scripting control, then until the cave leader has grunted orders re-arms a script timer from the script def whenever it notices the hero; then attacks the hero, releases control and, while BanditSacrifice lives, flags HobbesCloseby once it comes within 10 units of it
// Leaf: ?Main@CHobbeLarder@CQ_HobbeCaveScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D8F6D0, 640 bytes (+ int3 padding).
// Callees: CIsThingAlive predicate (vtable 0x012C32F0, CScriptThing copy 0x004ABE90 / dtor 0x004AA840), SetPredicate 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, the scripted-thing handle (CBaseObject ctor 0x0099A380, IsValid 0x00CD23B9,
//   Release 0x00CD2770, dtor 0x007E74D0, vtable 0x0127094C), CTimer (inline ctor RegisterTimer 87; dtor DeregisterTimer 88,
//   out-of-line copy 0x00CD4470) with SetTimer 89 / GetTimer 90 on pDSTGame 0x0143E8F8, the script def
//   0x0143E90C (+0xCC8), IsDistanceBetweenThingsUnder 0x00CBE2FF (__fastcall), CCharString 0x0099EBF0 / 0x0099EAE0; CGameScriptInterfaceBase
//   slots 7 NewScriptFrame, 8 StartScriptingEntity, 70 GetHero, 72 GetThingWithScriptName, 451 GiveThingBestEnemyTarget;
//   CScriptThing slot 16 IsAwareOfHero (+0x40), the impl's slot 75 IsAlive (+0x12c). String "BanditSacrifice" 0x012D5788.
// Layout: entity-script model of the landed CDrinkingHobbe::Main 0x00D9BF60 (its GameCalls interface copy replaced by the shared header, NF78), CScriptThing
//   IsAlive as the landed CBRIAR_ROSE_IMPOSTER::Main 0x00D81820. CHobbeLarder (Ego_r.pdb, 28 bytes): ParentClass +0x14,
//   PMasterData +0x18; CQ_HobbeCaveScript KingGruntedOrders PDB +0x74 / retail +0x60, HobbesCloseby PDB +0x7f / retail +0x6b.
// Shape: generated script code (`if (IsActiveThreadTerminating()) return;` after every statement); CTimer has inline ctor and
//   dtor (VC7.1 expands the dtor at the two early returns inside the first loop and calls the out-of-line copy elsewhere).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/CTimer.h"
#include "engine/fable_script_distance.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST=0, SCRIPT_AI_PRIORITY_LOW=1, SCRIPT_AI_PRIORITY_MEDIUM=2, SCRIPT_AI_PRIORITY_HIGH=3, SCRIPT_AI_PRIORITY_HIGHEST=4 };
FABLE_FORCEINLINE NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }   // 0x004AB130 (slot 75)
inline CTimer::CTimer() { TimerIndex = pDSTGame->RegisterTimer(); }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
inline CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
inline long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
// agentNF60: the local CScriptDef model named these members descriptively; engine/CScriptDef.h (Ego_r / FableWin names at the
//   retail offsets) names them: LarderAlarmTime -> HC_HobbeGruntDelay (+0xcc8).
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"          // pGlobalScriptDef 0x0143E90C (CDefPointer<const CScriptDef>; agentNF60: was a local CScriptDef model and `CScriptDef* pGlobalScriptDef`)
#define FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CHOBBELARDER
#include "engine/CQ_HobbeCaveScript.h"
void NScript::CQ_HobbeCaveScript::CHobbeLarder::Main()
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
 CTimer timer;
 while (!ParentClass.KingGruntedOrders) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
  if (Me.IsAwareOfHero() && timer.GetTime() == 0) {
   if (IsActiveThreadTerminating()) return;
   timer = pGlobalScriptDef->HC_HobbeGruntDelay;
  }
 }
 if (IsActiveThreadTerminating()) return;
 Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
 handle.Release();
 CScriptThing sacrifice = Game->GetThingWithScriptName("BanditSacrifice");
 while (sacrifice.IsAlive()) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
  if (!ParentClass.HobbesCloseby && IsDistanceBetweenThingsUnder(Me, sacrifice, 10.0f)) {
   if (IsActiveThreadTerminating()) return;
   ParentClass.HobbesCloseby = true;
  }
 }
 if (IsActiveThreadTerminating()) return;
}
// NScript::CQ_WizardBattleScript::CInitialScreamerPoint::Main() -- maze battle screamer spawn point: until the maze is
//   defeated, waits for the hero to come within 20 units, then (while fewer than three screamers live) spawns a
//   CREATURE_SCREAMER_01 "SpawnedScreamer" at the point, sets the hero as its best enemy target and counts it alive until it
//   dies; then waits for the hero to move more than 20 units away
// Leaf: ?Main@CInitialScreamerPoint@CQ_WizardBattleScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E1BC70, 751 bytes (+ int3 padding).
// Callees: GameCalls (g_pGameScriptInterface 0x0143E8F8) slots 7 NewScriptFrame, 70 GetHero, 91 CreateCreature, 451
//   GiveThingBestEnemyTarget; CIsThingAlive predicate (vtable 0x012C32F0, CScriptThing copy 0x004ABE90 / dtor 0x004AA840),
//   SetPredicate 0x00F35B10, IsActiveThreadTerminating 0x00F35B30, IsDistanceBetweenThingsUnder 0x00CBE2FF /
//   IsDistanceBetweenThingsOver 0x00CBE3EA (__fastcall), the scripted-thing handle (CBaseObject ctor 0x0099A380 / dtor
//   0x0099A430, vtables 0x0127094C / 0x0126008C, out-of-line dtor 0x007E74D0), CScriptThing slots 6 GetPos (+0x18) and 75
//   IsAlive (+0x12c, called virtually), CCharString 0x0099EBF0 / 0x0099EAE0. Strings "SpawnedScreamer" 0x012E104C,
//   "CREATURE_SCREAMER_01" 0x012E1034.
// Layout: entity-script model of the landed CLeader::Main 0x00EF3F00 (same chunk); CInitialScreamerPoint (Ego_r.pdb, 32
//   bytes): ParentClass +0x14, CurrentAlpha +0x1c; CQ_WizardBattleScript MazeDefeated PDB +0x63 / retail +0x4f,
//   NumberOfScreamersAlive PDB +0x68 / retail +0x54 (the quest-script base delta 0x14).
// Shape: generated script code; the (never started) handle and the spawned screamer are destructor-less views: the handle
//   is destroyed inline at the two distance-wait exits and out of line elsewhere; the screamer always out of line.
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
#include "engine/fable_script_distance.h"
FABLE_FORCEINLINE NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
inline bool CScriptThing::IsDead() const { return !IsAlive(); }
namespace NScript {
class CQ_WizardBattleScript {
public:
 unsigned char BaseState[0x4f];
 bool MazeDefeated;                                 // +0x4F (PDB +0x63)
 unsigned char _pad50[4];
 long NumberOfScreamersAlive;                       // +0x54 (PDB +0x68)
 class CInitialScreamerPoint;
};
}
namespace NScript {
class CQ_WizardBattleScript::CInitialScreamerPoint : public CEntityScriptBase {   // class table 0x012E10CC
public:
 CQ_WizardBattleScript* ParentClass;                // +0x14
 void* PMasterData;                                 // +0x18
 long CurrentAlpha;                                 // +0x1c
private:
 virtual void Main();                               // slot 1
};
}
void NScript::CQ_WizardBattleScript::CInitialScreamerPoint::Main()
{
 SetPredicate(NScript::CIsThingAlive(Me));
 Game->NewScriptFrame();
 if (IsActiveThreadTerminating()) return;
 CScriptGameResourceObjectScriptedThingBase handle;
 while (!ParentClass->MazeDefeated) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
  while (!IsDistanceBetweenThingsUnder(Game->GetHero(), Me, 20.0f)) {
   Game->NewScriptFrame();
   if (IsActiveThreadTerminating()) return;
  }
  if (IsActiveThreadTerminating()) return;
  if (ParentClass->NumberOfScreamersAlive < 3 && !ParentClass->MazeDefeated) {
   if (IsActiveThreadTerminating()) return;
   CScriptThing screamer = Game->CreateCreature("CREATURE_SCREAMER_01", Me.GetPos(), "SpawnedScreamer", true);
   Game->GiveThingBestEnemyTarget(screamer, Game->GetHero());
   ++ParentClass->NumberOfScreamersAlive;
   while (!screamer.IsDead()) {
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating()) return;
   }
   if (IsActiveThreadTerminating()) return;
   --ParentClass->NumberOfScreamersAlive;
  }
  while (!IsDistanceBetweenThingsOver(Game->GetHero(), Me, 20.0f)) {
   Game->NewScriptFrame();
   if (IsActiveThreadTerminating()) return;
  }
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
}
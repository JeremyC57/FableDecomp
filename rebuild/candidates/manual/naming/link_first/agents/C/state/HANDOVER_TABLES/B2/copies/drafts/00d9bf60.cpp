// NScript::CQ_HobbeToothContestScript::CDrinkingHobbe::Main() -- Hobbe tooth contest drinking hobbe: takes scripting control, waits until it is hit (clearing the parent's DrinkingHobbesNotHit), then attacks whichever of the hero and Q_HobbeToothWhisper is nearer and idles until terminated
// Leaf: ?Main@CDrinkingHobbe@CQ_HobbeToothContestScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) NScript::CQ_HobbeToothContestScript::CDrinkingHobbe::Main @ 0x00D9BF60, 613 bytes (+ int3 padding).
// Callees: CIsThingAlive predicate (vtable 0x012C32F0, CScriptThing copy 0x004ABE90 / dtor 0x004AA840), SetPredicate
// 0x00F35B10, IsActiveThreadTerminating 0x00F35B30, CBaseObject ctor 0x0099A380 / the scripted-thing handle's
// IsValid 0x00CD23B9 / Release 0x00CD2770 / dtor 0x007E74D0 (vtable 0x0127094C), GetSquaredDistanceBetweenThings
// 0x00CBE583 (__fastcall, float), CCharString 0x0099EBF0 / 0x0099EAE0; GameCalls slots 7 NewScriptFrame, 8
// StartScriptingEntity, 70 GetHero, 72 GetThingWithScriptName (by value), 451 GiveThingBestEnemyTarget; CScriptThing slot
// 21 MsgIsHitBy (+0x54). Strings "" 0x0122D70E, "Q_HobbeToothWhisper" 0x012D6788.
// Layout: entity-script model of the landed CGuardInWoods::Main 0x00D864B0 (GameCalls interface copied from it) with the
// CScriptThing modelled as its real polymorphic class (vptr + counted pointer words) so slot 21 can be called on Me;
// the scripted-thing handle as the landed CUndeadRisingZombieAttacker::Main 0x00E0CFF0. CDrinkingHobbe (Ego_r.pdb, 28
// bytes): ParentClass +0x14, PMasterData +0x18; CQ_HobbeToothContestScript::DrinkingHobbesNotHit PDB +0x6e = retail
// +0x5a (quest-script base 0x14 smaller).
// Shape: generated script code (`if (IsActiveThreadTerminating()) return;` after every statement); the by-value
// CScriptThing results need the CScriptThing destructor declared on the class itself.
// Naming wave 35: identity reg 00d9a42c "DrinkingHobbe" in 00d9a190; Alloc 00d9be30; vtable 012d6b10 slot 1; PDB ?Main@CDrinkingHobbe@CQ_HobbeToothContestScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CDrinkingHobbe::Main (wave3/labels_alloc.tsv); PDB ?Main@CDrinkingHobbe@CQ_HobbeToothContestScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CDrinkingHobbe@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic); outer stand-in CQ_HobbeToothContestScript moved into NScript); same bytes.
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
float FABLE_FASTCALL GetSquaredDistanceBetweenThings(const CScriptThing& a, const CScriptThing& b);   // 0x00CBE583
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }

namespace NScript {
class CQ_HobbeToothContestScript {
public:
 unsigned char BaseState[0x5a];
 bool DrinkingHobbesNotHit;                         // +0x5a (PDB +0x6e)
public:
    class CDrinkingHobbe;            // the entity class below (naming wave 35)
};
}
using NScript::CQ_HobbeToothContestScript;

namespace NScript {
class CQ_HobbeToothContestScript::CDrinkingHobbe : public CEntityScriptBase {
public:
 virtual CScriptBase* GetParentScript() const;
 CQ_HobbeToothContestScript* ParentClass;           // +0x14
 void* PMasterData;                                 // +0x18
private:
    virtual void Main();                          // PDB ?Main@CDrinkingHobbe@CQ_HobbeToothContestScript@NScript@@EAEXXZ
};
}
void NScript::CQ_HobbeToothContestScript::CDrinkingHobbe::Main()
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
 while (ParentClass->DrinkingHobbesNotHit) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
  if (Me.MsgIsHitBy("")) {
   if (IsActiveThreadTerminating()) return;
   ParentClass->DrinkingHobbesNotHit = false;
  }
 }
 if (IsActiveThreadTerminating()) return;
 float heroDistance = GetSquaredDistanceBetweenThings(Me, Game->GetHero());
 float whisperDistance = GetSquaredDistanceBetweenThings(Me, Game->GetThingWithScriptName("Q_HobbeToothWhisper"));
 if (whisperDistance < heroDistance) {
  if (IsActiveThreadTerminating()) return;
  Game->GiveThingBestEnemyTarget(Me, Game->GetThingWithScriptName("Q_HobbeToothWhisper"));
 } else {
  if (IsActiveThreadTerminating()) return;
  Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
 }
 if (handle.IsValid())
  handle.Release();
 do {
  Game->NewScriptFrame();
 } while (!IsActiveThreadTerminating());
}

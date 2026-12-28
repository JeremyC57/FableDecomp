// NScript::CQ_WaspBossScript::CHornetDrone::Main() -- summoner: walk to the nearest Q_WB_DeadBody, feed on it until it notices the hero (play ST_FEED_OUTOF) or is hit by the hero, then make the hero its best enemy target
// Leaf: ?Main@CHornetDrone@CQ_WaspBossScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E11DC0, 942 bytes (+ int3 padding).
// Callees: CIsThingAlive predicate (vtable 0x012C32F0), SetPredicate 0x00F35B10, IsActiveThreadTerminating 0x00F35B30, scripted-thing
//   handle (CBaseObject ctor 0x0099A380, IsValid 0x00CD23B9, Release 0x00CD2770, MoveToThing 0x007E7300, ClearCommands 0x007E7360,
//   PlayAnimation 0x007E73D0, PlayLoopingAnimation 0x007E73F0, ClearAllActionsIncludingLoopingAnimations 0x007E7410,
//   IsPerformingScriptTask 0x007E7450, dtor 0x007E74D0); GameCalls slots 7, 8, 70 GetHero, 77 GetNearestWithScriptName, 451
//   GiveThingBestEnemyTarget; CScriptThing slots 16 IsAwareOfHero, 21/41/42 hit tests. Strings "Q_WB_DeadBody" 0x012E0564,
//   "ST_FEED_INTO" 0x012E0554, "ST_FEED_LOOP" 0x012E0544, "ST_FEED_OUTOF" 0x012E0534, "SCRIPT_NAME_HERO" 0x0125D1C8.
// Layout: entity-script model of the landed CInfectedBalverine::Main 0x00E02470 (GameCalls / CScriptThing interfaces copied from it);
//   only {vptr, Game +4, Me +8} of the entity script are touched.
// Shape: the watch loop is while (!IsActiveThreadTerminating()) (its rotated head is the lone pre-loop check, its latch falls into a
//   duplicated epilogue); both exits goto one shared attack tail. An if-return + for(;;) form compiles to a rotated aware test.
// Naming wave 35: identity reg 00e0ee87 "HornetDrone" in 00e0ea40; Alloc 00e11cd0; vtable 012e0518 slot 1; PDB ?Main@CHornetDrone@CQ_WaspBossScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); replaces NScript::CQ_WizardBattleScript::CSummoner1::Main: PDB has no such member (wave3/labels_alloc.tsv); PDB ?Main@CHornetDrone@CQ_WaspBossScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CSummoner1@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic); class CSummoner1 renamed CHornetDrone); same bytes. Also: global 0x01375748 respelled NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations.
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
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }

namespace NScript {
class CQ_WaspBossScript {    // the PDB owner script; only its nested entity class is modelled here
public:
    class CHornetDrone;
};
}
using NScript::CQ_WaspBossScript;
namespace NScript {
class CQ_WaspBossScript::CHornetDrone : public CEntityScriptBase {
public:
 virtual CScriptBase* GetParentScript() const;
private:
    virtual void Main();                          // PDB ?Main@CHornetDrone@CQ_WaspBossScript@NScript@@EAEXXZ
};
}
void NScript::CQ_WaspBossScript::CHornetDrone::Main()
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
 handle.MoveToThing(Game->GetNearestWithScriptName(Me, "Q_WB_DeadBody"), 0.3f, (EScriptEntityMoveType)1, false, false, false, true);
 while (handle.IsPerformingScriptTask()) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 handle.PlayAnimation("ST_FEED_INTO", false, false, true, false, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
 handle.PlayLoopingAnimation("ST_FEED_LOOP", -1, false, false, true, false, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
 while (!IsActiveThreadTerminating()) {
  if (Me.IsAwareOfHero()) {
   if (IsActiveThreadTerminating()) return;
   handle.ClearCommands();
   handle.ClearAllActionsIncludingLoopingAnimations();
   handle.PlayAnimation("ST_FEED_OUTOF", false, false, true, true, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
   while (handle.IsPerformingScriptTask()) {
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating()) return;
   }
   goto attack;
  }
  if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO")))
   goto attack;
  Game->NewScriptFrame();
 }
 return;
attack:
 if (IsActiveThreadTerminating()) return;
 Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
 handle.Release();
}

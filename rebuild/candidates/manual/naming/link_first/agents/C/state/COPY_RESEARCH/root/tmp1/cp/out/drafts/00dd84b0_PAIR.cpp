// NScript::CQ_PrisonEscapeRescueMotherScript::CGuardMotherEscape::Main() -- quest 55 guard watching the hero's mother: takes scripting control, turns hostile to the hero, then until the hero can see or hear him moans now and then (1 in 500 frames while the hero is within the script-def range); once noticed he is surprised by the hero, attacks him and releases scripted control
// Leaf: ?Main@CGuardMotherEscape@CQ_PrisonEscapeRescueMotherScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DD84B0, length 733 bytes (+ int3 padding).
// Callees: the entity-script machinery of the landed CDyingVillager::Main 0x00D7F460 (CIsThingAlive predicate, SetPredicate
//   0x00F35B10, IsActiveThreadTerminating 0x00F35B30, scripted-thing handle 0x0099A380 / 0x00CD23B9 / 0x00CD2770 / 0x007E74D0,
//   ~CScriptThing 0x004AA840) plus IsDistanceBetweenThingsUnder 0x00CBE2FF (__fastcall) and rand 0x00BFEB16; GameCalls
//   slots 7 NewScriptFrame, 8 StartScriptingEntity, 70 GetHero, 72 GetThingWithScriptName, 364 AddNewConversation,
//   366 AddLineToConversation, 451 GiveThingBestEnemyTarget, 597 EntitySetThingAsEnemyOfThing,
//   632 CanThingBe_Seen_ByOtherThing, 635 CanThingBe_Heard_ByOtherThing.
// Data: "MotherTorture" 0x012DBAB8, "TEXT_QST_055_GUARD_MOANING_ABOUT_STUFF" 0x012DC424,
//   "TEXT_QST_055_GUARD_SURPRISED_BY_HERO" 0x012DC3FC; the script def 0x0143E90C (+0xdc4: the moaning range, a long).
// Layout: Ego_r.pdb CGuardMotherEscape: CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18.
// Shape: the looked-up mother is held to the end but not otherwise used; ebp is shrink-wrapped below the start-up waits.
// Naming wave 35: identity reg 00dd2fb6 "GuardMotherEscape" in 00dd2ce0; Alloc 00dd83c0; vtable 012dc3e0 slot 1; PDB ?Main@CGuardMotherEscape@CQ_PrisonEscapeRescueMotherScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CGuardMotherEscape::Main (wave3/labels_alloc.tsv); PDB ?Main@CGuardMotherEscape@CQ_PrisonEscapeRescueMotherScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CGuardMotherEscape@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic)); same bytes. Also: global 0x01375748 respelled NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations.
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
#include <stdlib.h>
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"          // pGlobalScriptDef 0x0143E90C
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST = 0, SCRIPT_AI_PRIORITY_LOW = 1, SCRIPT_AI_PRIORITY_MEDIUM = 2, SCRIPT_AI_PRIORITY_HIGH = 3, SCRIPT_AI_PRIORITY_HIGHEST = 4 };
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
bool FABLE_FASTCALL IsDistanceBetweenThingsOver(const CScriptThing& a, const CScriptThing& b, float distance);    // 0x00CBE3EA
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }

namespace NScript {
class CQ_PrisonEscapeRescueMotherScript {    // the PDB owner script; only its nested entity class is modelled here
public:
    class CGuardMotherEscape;
};
}
using NScript::CQ_PrisonEscapeRescueMotherScript;
namespace NScript {
class CQ_PrisonEscapeRescueMotherScript::CGuardMotherEscape : public CEntityScriptBase {
public:
 virtual CScriptBase* GetParentScript() const;
 void* ParentClass;                                  // +0x14
 void* PMasterData;                                  // +0x18
private:
    virtual void Main();                          // PDB ?Main@CGuardMotherEscape@CQ_PrisonEscapeRescueMotherScript@NScript@@EAEXXZ
};
}
void NScript::CQ_PrisonEscapeRescueMotherScript::CGuardMotherEscape::Main()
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
 CScriptThing mother = Game->GetThingWithScriptName("MotherTorture");
 Game->EntitySetThingAsEnemyOfThing(Me, Game->GetHero());
 while (!Game->CanThingBe_Seen_ByOtherThing(Game->GetHero(), Me) && !Game->CanThingBe_Heard_ByOtherThing(Game->GetHero(), Me)) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
  if (IsDistanceBetweenThingsUnder(Game->GetHero(), Me, (float)pGlobalScriptDef->PrisonGuardMumbleAudioDistance) && rand() % 500 == 0) {
   if (IsActiveThreadTerminating()) return;
   long conversation = Game->AddNewConversation(Me, false, false);
   Game->AddLineToConversation(conversation, "TEXT_QST_055_GUARD_MOANING_ABOUT_STUFF", false, Me, Game->GetHero());
  }
 }
 if (IsActiveThreadTerminating()) return;
 long conversation = Game->AddNewConversation(Me, false, false);
 Game->AddLineToConversation(conversation, "TEXT_QST_055_GUARD_SURPRISED_BY_HERO", false, Me, Game->GetHero());
 Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
 if (handle.IsValid())
  handle.Release();
}

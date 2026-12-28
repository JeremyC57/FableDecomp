// NScript::CQ_TraderConflictGoodScript::CTC_BanditHostageKeeper::Main() -- bandit security guard: take scripting control, wait until the hero is within 15 units, then one time in five shout the next of the parent's two attack lines at the hero (cycling the parent's line counter), and idle until the thread ends
// Leaf: ?Main@CTC_BanditHostageKeeper@CQ_TraderConflictGoodScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DFBA60, 643 bytes (+ int3 padding), plain `ret`.
// Callees: the entity-script machinery of the landed CHTE_Audience::Main 0x00D6B240 (CIsThingAlive predicate, SetPredicate
//   0x00F35B10, IsActiveThreadTerminating 0x00F35B30, scripted-thing handle 0x0099A380 / 0x00CD23B9 / 0x00CD2770 /
//   0x007E74D0, ~CScriptThing 0x004AA840), IsDistanceBetweenThingsUnder 0x00CBE2FF (__fastcall), rand 0x00BFEB16,
//   CCharString 0x0099EBF0 / ~ 0x0099EAE0; GameCalls slots 7 NewScriptFrame, 8 StartScriptingEntity, 70 GetHero,
//   364/365/366 AddNewConversation / AddPersonToConversation / AddLineToConversation.
// Data: "TEXT_QST_B11_BANDIT_SECURITY_ATTACK_HERO_10" 0x012DECF4, "..._20" 0x012DED20.
// Layout: CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14; the parent's attack-line counter +0x5c (descriptive).
// Naming wave 35: identity reg 00dfa567 "TC_BanditHostageKeeper" in 00dfa450; Alloc 00dfb990; vtable 012dedc0 slot 1; PDB ?Main@CTC_BanditHostageKeeper@CQ_TraderConflictGoodScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CTC_BanditHostageKeeper::Main (wave3/labels_alloc.tsv); PDB ?Main@CTC_BanditHostageKeeper@CQ_TraderConflictGoodScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CTC_BanditHostageKeeper@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic)); same bytes. Also: global 0x01375748 respelled NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations.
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
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST = 0, SCRIPT_AI_PRIORITY_LOW = 1, SCRIPT_AI_PRIORITY_MEDIUM = 2, SCRIPT_AI_PRIORITY_HIGH = 3, SCRIPT_AI_PRIORITY_HIGHEST = 4 };
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
struct CQ_BanditSecurityParent {
 unsigned char _pad[0x5c];
 long          AttackLineIndex;                      // +0x5c (descriptive)
};
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }

namespace NScript {
class CQ_TraderConflictGoodScript {    // the PDB owner script; only its nested entity class is modelled here
public:
    class CTC_BanditHostageKeeper;
};
}
using NScript::CQ_TraderConflictGoodScript;
namespace NScript {
class CQ_TraderConflictGoodScript::CTC_BanditHostageKeeper : public CEntityScriptBase {
public:
 virtual CScriptBase* GetParentScript() const;
 CQ_BanditSecurityParent* ParentClass;               // +0x14
 void* PMasterData;                                  // +0x18
private:
    virtual void Main();                          // PDB ?Main@CTC_BanditHostageKeeper@CQ_TraderConflictGoodScript@NScript@@EAEXXZ
};
}
void NScript::CQ_TraderConflictGoodScript::CTC_BanditHostageKeeper::Main()
{
 SetPredicate(NScript::CIsThingAlive(Me));
 Game->NewScriptFrame();
 if (IsActiveThreadTerminating()) return;
 CScriptGameResourceObjectScriptedThingBase handle;
 if (handle.IsValid())
  handle.Release();
 while (!Game->StartScriptingEntity(Me, handle, SCRIPT_AI_PRIORITY_MEDIUM)) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 while (!IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 15.0f)) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 if (rand() % 5 == 0) {
  if (IsActiveThreadTerminating()) return;
  long conversation = Game->AddNewConversation(Me, false, false);
  Game->AddPersonToConversation(conversation, Game->GetHero());
  switch (ParentClass->AttackLineIndex) {
  case 0:
   Game->AddLineToConversation(conversation, "TEXT_QST_B11_BANDIT_SECURITY_ATTACK_HERO_10", false, Me, Game->GetHero());
   break;
  case 1:
   Game->AddLineToConversation(conversation, "TEXT_QST_B11_BANDIT_SECURITY_ATTACK_HERO_20", false, Me, Game->GetHero());
   break;
  default:
   Game->AddLineToConversation(conversation, "TEXT_QST_B11_BANDIT_SECURITY_ATTACK_HERO_20", false, Me, Game->GetHero());
   break;
  }
  if (ParentClass->AttackLineIndex < 1)
   ++ParentClass->AttackLineIndex;
  else
   ParentClass->AttackLineIndex = 0;
 }
 if (handle.IsValid())
  handle.Release();
 do {
  Game->NewScriptFrame();
 } while (!IsActiveThreadTerminating());
}

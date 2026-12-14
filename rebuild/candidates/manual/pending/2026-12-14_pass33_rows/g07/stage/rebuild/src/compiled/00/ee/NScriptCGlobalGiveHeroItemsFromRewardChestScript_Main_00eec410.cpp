// NScript::CGlobal_GiveHeroItemsFromRewardChestScript::Main() -- global script run when the hero uses a reward chest: keeps the quest persistent, hands the hero the items of the most recently used target and removes it, waits for player control, then (for the reward-on-death chest, an adult hero) shows tutorial 10 and waits for it to be clicked past; finally deactivates the quest
// Leaf: ?Main@CGlobal_GiveHeroItemsFromRewardChestScript@NScript@@UAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountBlock (= CCPPointerInfo) members References->RefCount are the header CCPPointerInfo's (same offsets).
// Plan phase 4 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line, as retail calls them here).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EEC410, length 629 bytes (+ int3 padding).
// Callees: CScriptBase::SetPredicate 0x00CB7920 / IsActiveThreadTerminating 0x00CB7940, the CIsThingConscious filter
//   (vtable 0x012C2FE8, as in the landed CUndeadRisingZombieAttacker::Main 0x00E0CFF0), CScriptThing copy 0x004ABE90 /
//   ~CScriptThing 0x004AA840, CCharString(const CCharString&) 0x0099EC30 / ~CCharString 0x0099EAE0, Compare 0x00411570
//   (the inlined CCharString == of the landed 0x00E6A000); the thing impl's slots 2 GetDefName and 75 IsAlive; CGameScriptInterface
//   slots 7 NewScriptFrame, 41 MsgIsTutorialClickedPast, 70 GetHero, 108 RemoveThing, 118 DisplayTutorial,
//   124 GiveHeroItemsFromContainer, 216 IsHeroChild, 281 DeactivateQuestLater, 290 SetQuestAsPersistent,
//   319 GetMostRecentValidUsedTarget, 394 IsHeroControlledByPlayer, 655 GetActiveQuestName.
// Data: "OBJECT_CHEST_REWARD_ON_DEATH" 0x012694D4, "" 0x0122D70E, the empty string 0x0143E8EC.
// Layout: engine/CGlobal_GiveHeroItemsFromRewardChestScript.h (base CLevelScriptNoMasterBase, Game +0x40).
// Shape: the target's IsAlive / GetDefName are the inline CScriptThing virtuals expanded on the local.
// Naming wave 35: identity CScriptInfoManager::RegisterScripts 00cd52d0 stores Alloc 00eec750 at 00cda0dd with name "Global_GiveHeroItemsFromRewardChest"; Alloc news + stores script vtable 012f5730; PDB ?Alloc@CGlobal_GiveHeroItemsFromRewardChestScript@NScript@@SIPAVCScriptBase@@; script vtable slot 2 (slot 1 pushes "Main" 0x012C2F94); PDB Main; refs=1; was CGlobal_GiveHeroItemsFromRewardChestScript::Main (namespace spelling) (wave3/labels_alloc.tsv); PDB ?Main@CGlobal_GiveHeroItemsFromRewardChestScript@NScript@@UAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CGlobal_GiveHeroItemsFromRewardChestScript@@UAEXXZ`; this source now defines the PDB member (class model unchanged); same bytes. Also: global 0x01375748 respelled NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations.
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): 0x0143E8EC is CScriptThing::NullString (?NullString@CScriptThing@@2VCCharString@@A, the
//   engine/CScriptThing.h spelling; Ego_r.pdb + FableWin.pdb `dynamic initializer for 'CScriptThing::NullString'', initializer 0x01224C50 landed by agentFAM09); was g_EmptyString.
// Re-port (agent DEF65, run mainsb; PRIORITY beh71): the row-local class on CScriptBase with its own GSI and the 845-slot local GameCalls model
//   replaced by the shared engine/CGlobal_GiveHeroItemsFromRewardChestScript.h (base CLevelScriptNoMasterBase, the first LF_BCLASS in Ego_r.pdb
//   and FableWin.pdb) and engine/CGameScriptInterfaceBase.h; the local CCharString / CBasicString, CPredicateBase, CIsThingAlive, CIsThingConscious
//   and CScriptThingImp models replaced by the shared headers (CCharString == const char* expanded in place: FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
//   + FABLE_RETAIL_CBASICSTRING_TEXT_EQ_INLINE; Compare 0x00411570 is now the header's CBasicString<char>::Compare, called, no same-TU body).
//   The target's IsAlive / GetDefName stay the row's two static inline helpers (now on the header's CScriptThing; no CScriptThingImp), so the
//   object gains no CScriptThing::IsAlive / GetDefName pick-any copy. Same bytes.
// Respell (pass 33 rows, NullString unit, 2026-12-14): CScriptThing::NullString is protected in both PDBs (Ego_r / FableWin PUB32
//   ?NullString@CScriptThing@@1VCCharString@@A, Ego_d LF_STMEMBER 0xBCD2); this row takes the header's protected spelling.
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_INLINE
#include "fable_compiler.h"
#include <string.h>
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingConscious.h"
#include "engine/CGlobal_GiveHeroItemsFromRewardChestScript.h"
static inline bool IsThingAlive(const CScriptThing& t)
{
 return t.PImp.Data && t.PImp.Data->IsAlive();
}
// Fidelity: scaffolding, not retail: retail inlines CScriptThing::GetDefName here, a member, which reads the protected static
//   NullString (both PDBs: protected). This derived scope names it the same way; it is never instantiated and emits nothing.
struct CScriptThingNullStringAccess : CScriptThing {
 static const CCharString& Get() { return NullString; }
};
static inline CCharString DefNameOf(const CScriptThing& t)
{
 if (t.PImp.Data == 0)
  return CScriptThingNullStringAccess::Get();
 return t.PImp.Data->GetDefName();
}
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }

void NScript::CGlobal_GiveHeroItemsFromRewardChestScript::Main()
{
 SetPredicate(NScript::CIsThingConscious(Game->GetHero()));
 Game->NewScriptFrame();
 if (IsActiveThreadTerminating()) return;
 Game->SetQuestAsPersistent(Game->GetActiveQuestName(), false);
 bool rewardChest = false;
 CScriptThing target = Game->GetMostRecentValidUsedTarget();
 if (IsThingAlive(target)) {
  if (IsActiveThreadTerminating()) return;
  if (DefNameOf(target) == "OBJECT_CHEST_REWARD_ON_DEATH") {
   if (IsActiveThreadTerminating()) return;
   rewardChest = true;
  }
  Game->GiveHeroItemsFromContainer(target, false);
  Game->RemoveThing(target, false, true);
 }
 while (!Game->IsHeroControlledByPlayer()) {
  Game->NewScriptFrame();
  if (IsActiveThreadTerminating()) return;
 }
 if (IsActiveThreadTerminating()) return;
 if (rewardChest) {
  if (IsActiveThreadTerminating()) return;
  if (!Game->IsHeroChild()) {
   if (IsActiveThreadTerminating()) return;
   if (Game->DisplayTutorial((ETutorialCategory)10)) {
    if (IsActiveThreadTerminating()) return;
    while (!Game->MsgIsTutorialClickedPast()) {
     Game->NewScriptFrame();
     if (IsActiveThreadTerminating()) return;
    }
    if (IsActiveThreadTerminating()) return;
   }
  }
 }
 Game->DeactivateQuestLater(Game->GetActiveQuestName(), 0);
}
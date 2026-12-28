// NScript::CPersonalScript_EmptyScript::CMeanBandit::Main() -- the mean bandit entity script: under an alive predicate on Me, loop while the thread runs: bind Me's hands and wait until the hero is unclothed, then free the hands, let Me steal stealable items with a zero combat break-off range for as long as the hero stays unclothed, then reset both and wait a frame
// Leaf: ?Main@CMeanBandit@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EF4320, 420 bytes, thiscall, plain `ret`, no frame pointer, no EH frame.
// Identity (proven): slot 1 (Main) of the CMeanBandit entity vtable 0x012F6488 (only reference .rdata 0x012F648C); Ego_r.pdb and
//   FableWin.pdb ?Main@CMeanBandit@CPersonalScript_EmptyScript@NScript@@EAEXXZ (private virtual).
// Callees: CScriptThing copy 0x004ABE90 (called for the CIsThingAlive temporary and the Reset* arguments, expanded for the Set*
//   arguments), NScript::CIsThingAlive (vtable 0x012C32F0, ctor expanded, ~CIsThingAlive 0x00E241B0 called),
//   CEntityScriptBase::SetPredicate 0x00F35B10 / IsActiveThreadTerminating 0x00F35B30; CGameScriptInterfaceBase slots 7
//   NewScriptFrame (+0x1c), 188 IsHeroNaked (+0x2f0), 494 EntitySetAsHavingBoundHands (+0x7b8), 817 SetCombatNearbyBreakOffRange
//   (+0xcc4), 819 ResetCombatNearbyBreakOffRange (+0xccc), 820 SetStealStealableItems (+0xcd0), 822 ResetStealStealableItems (+0xcd8).
// Shape: &Me (this+8) lives in edi for the whole function; the wait loops are the script macro `while (cond) { NewScriptFrame();
//   if (terminating) return; } if (terminating) return;`; the by-value CScriptThing arguments are built straight in their stack slots.
// ~CIsThingAlive is only declared here (home 0x00E241B0): with its body in sight the compiler expands it in this Main.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31
#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
#define FABLE_RETAIL_MEANBANDIT_ORIGINAL_BODY
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/TRetVoid.h"
inline CScriptThing::~CScriptThing() { }   // 0x004AA840
inline NScript::CIsThingAlive::~CIsThingAlive() { }   // 0x00E241B0
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const NScript::CIsThingAlive& other) { return new NScript::CIsThingAlive(other); }
}
#if defined(_MSC_VER) && _MSC_VER < 1400
#define for if(0){}else for
#endif
#include "engine/CPersonalScript_EmptyScript.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#undef for
#endif

// Fidelity: scaffolding, not retail: this helper constructs the class, so that the compiler writes its table and its Main here; the Alloc of each entity stays in its own row.
namespace {
CEntityScriptBase* CreateMeanBandit(NScript::CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return new NScript::CPersonalScript_EmptyScript::CMeanBandit(parent, data, me);
}
}

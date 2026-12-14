#define FABLE_RETAIL_CSCRIPTTHING_INLINE_NAME_PASS33
#define FABLE_RETAIL_SCRIPT_LITERAL_EQUALITY_PASS33
// NScript::CQ_AmbushTradersScript::WatchForEnemyDeath(CScriptThing enemy) -- the per-enemy "WatchForEnemyDeath" spawned thread of the Ambush Traders quest: remember the enemy's def name, then every script frame ask the enemy who killed it; once someone has and the killer is the hero, decrease the quest's count for that def (EntityCountDecrease); stop when the thread is terminated
// Revisit: inline-depth -- byte-exact, but reached with #pragma inline_depth regions retail most likely never wrote; redo pragma-free once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Leaf: ?WatchForEnemyDeath@CQ_AmbushTradersScript@NScript@@QAEXVCScriptThing@@@Z
// Flags: /O2 /Oy /W3
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F08590, 839 bytes (`ret 0Ch`: the by-value CScriptThing, destroyed by the callee).
// Identity: Ego_r.pdb / FableWin.pdb ?WatchForEnemyDeath@CQ_AmbushTradersScript@NScript@@QAEXVCScriptThing@@@Z; the landed
//   CAT_Sentry::Init 0x00F08E90 (and five more spawners: 0x00F08509, 0x00F08BB3, 0x00F091D9, 0x00F094AE, 0x00F095BE) store
//   0x00F08590 in a CSpawnedFunc1<CQ_AmbushTradersScript, CScriptThing> named "WatchForEnemyDeath".
// Callees: CBaseClass() 0x0099A2D0 / ~CBaseClass 0x0099A2E0, operator delete 0x00BFE9BC, ~CScriptThing 0x004AA840,
//   CScriptBase::IsActiveThreadTerminating 0x00CB7940, CCharString copy 0x0099EC30, ~CCharString 0x0099EAE0,
//   CBasicString<char>::Compare 0x00411570, CQ_AmbushTradersScript::EntityCountDecrease(CCharString) 0x00F088E0;
//   inline CScriptThing wrappers GetName (slot 1), GetDefName (slot 2), MsgWhoKilledMe (slot 19), IsNull (slot 77), null
//   arms on CScriptThing::NullString 0x0143E8EC; Game slot 7 NewScriptFrame.
// Data: "SCRIPT_NAME_HERO" 0x0125D1C8, "" 0x0122D70E.
// Shape: the landed WatchForAssassinDead 0x00E39140 model: ~CScriptThing __forceinline, `for(;;)` with the terminate check
//   at the top; the one exit at which retail calls 0x004AA840 out of line is written under `#pragma inline_depth(0)`.
#include "fable_compiler.h"
#include <string.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#include "fable_string.h"
void operator delete(void* p);                          // 0x00BFE9BC (MSVCR71)
#include "engine/CCountedPointer.h"
#include "engine/CBaseClass.h"                         // polymorphic root: CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#define FABLE_RETAIL_NSCRIPT

#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#include "engine/CScriptThing.h"
inline CScriptThing::CScriptThing() {}
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) {}
FABLE_FORCEINLINE CScriptThing::~CScriptThing() {}
// Inline-budget: the retail watch expands the null-arm copy here, but
// the separately called slot 19 calls the copy constructor. The ordinary
// member definition in this TU emits 57 bytes against that owner's 40.
// Fidelity: this local expansion has no retail entry or vtable slot.
// The shared public PImp view permits the same null test and dispatch.
static inline CScriptThing MsgWhoKilledMe(const CScriptThing& thing) {
    if (thing.PImp.IsNull()) return thing;
    return thing.PImp->MsgWhoKilledMe();
}
inline bool CScriptThing::IsAlive() const {return !PImp.IsNull() && PImp->IsAlive();}
inline bool CScriptThing::IsNull() const {return PImp.IsNull() || PImp->IsNull();}
FABLE_FORCEINLINE CScriptThing& CScriptThing::operator=(const CScriptThing& other) {PImp = other.PImp; return *this;}
FABLE_FORCEINLINE CCharString CScriptThing::GetDefName() const {
    if (PImp.IsNull()) return NullString;
    return PImp->GetDefName();
}
// CGameScriptInterfaceBase is the retail abstract script interface from the shared headers (FABLE_RETAIL_NSCRIPT
//   opt-in: CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x0126009C, 917 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterfaceBase.h"
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#include "engine/CScriptBase.h"
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_DEATH_WATCH_PASS32
#include "engine/CQ_AmbushTradersScript.h"

void NScript::CQ_AmbushTradersScript::WatchForEnemyDeath(CScriptThing enemy)
{
    CScriptThing killer;
    CCharString defName = enemy.GetDefName();
    for (;;) {
        if (IsActiveThreadTerminating())
            return;
        killer = MsgWhoKilledMe(enemy);
        if (!killer.IsNull()) {
            if (IsActiveThreadTerminating())
                return;
            if (IsActiveThreadTerminating())
                return;
            if (ScriptTextEquals(killer.GetName(), "SCRIPT_NAME_HERO")) {
                if (IsActiveThreadTerminating())
#pragma inline_depth(0)
                    return;
#pragma inline_depth()
                EntityCountDecrease(defName);
            }
            break;
        }
        Game.NewScriptFrame();
    }
}
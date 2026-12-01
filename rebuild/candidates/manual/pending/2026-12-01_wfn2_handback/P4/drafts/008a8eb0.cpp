// CGameScriptInterface::EntitySetAttackThingImmediately(const CScriptThing& attacker, const CScriptThing& target, bool, bool) const -- when both things are alive and the attacker carries flag bit 3 of +0x6c, make an attack-thing action its current action
// Leaf: ?EntitySetAttackThingImmediately@CGameScriptInterface@@UBEXABVCScriptThing@@0_N1@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe @ 0x008A8EB0, 102 bytes, `ret 0x10`; Ego_r.pdb same symbol. The two bool arguments are not read.
// Body: a = attacker.GetPThing(), t = target.GetPThing() (CScriptThing slot 11, both fetched first); if a alive (non-null,
// bit 0 of +0x91 clear), t alive, and a's +0x6c bit 3: a->SetCurrentAction(<action>(a, t)) (0x006644F0) on a 0x118-byte
// temporary built by 0x008AE160 (owner, target), destroyed by ~CCombatActionBase 0x0062E900.
// Layout: CThing +0x6c flag byte / +0x91 dead bit and CCombatActionBase (retail 0x114 bytes) as the landed
// CCreatureAction_BanditKingGetHit::FinishAction 0x008C92C0. The action class (ctor 0x008AE160, callers 0x008A8EF6,
// 0x00962FEE, 0x00963C84) is CCreatureAction_InterruptableMidAttack (name fix below).
// Shape: /O2 (16-aligned entry).
// Name fix (agentNF7 2026-11-10): SetCurrentAction 0x006644F0 takes const CCreatureActionBase& (Ego_r.pdb); the local CCombatActionBase stand-in (no base) replaced by the shared engine/CCombatActionBase.h, so the temporary's dtor binds ??1CCombatActionBase@@UAE@XZ 0x0062E900.
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
inline bool IS_THING_ALIVE(const CThing* t)
{
    return t != 0 && !t->IsDead();
}
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatActionBase.h"   // ~CCombatActionBase 0x0062E900 (virtual), base CCreatureActionBase (Ego_r.pdb)
class CCreatureActionBase;
class CThingCreatureBase : public CThing { public:
    bool SetCurrentAction(const CCreatureActionBase& action);   // 0x006644F0
};
// Name fix (WN2D, 2026-12-01, wfn2 pool 4): the 0x118-byte action built by 0x008AE160 is Ego_r.pdb / FableWin.pdb
//   ??0CCreatureAction_InterruptableMidAttack@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z (owner and target by reference), the class
//   engine/CCreatureAction_InterruptableMidAttack.h models (FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACK_PROTOTYPE: RTTI base
//   CCombatActionBase, InterruptTime +0x114, sizeof 0x118; the ctor under FABLE_RETAIL_VERSUS_ENEMY_ACTIONS_PASS29). The made-up
//   CCreatureAction_AttackThing stand-in is gone; neither pointer was null-tested (R489-3).
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACK_PROTOTYPE
#define FABLE_RETAIL_VERSUS_ENEMY_ACTIONS_PASS29
#include "engine/CCreatureAction_InterruptableMidAttack.h"
#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
void CGameScriptInterface::EntitySetAttackThingImmediately(const CScriptThing& attacker, const CScriptThing& target, bool, bool) const
{
    CThing* a = attacker.GetPThing();
    CThing* t = target.GetPThing();
    if (IS_THING_ALIVE(a) && IS_THING_ALIVE(t) && (a->GetTypeFlags() & 8))
    {
        CThingCreatureBase* creature = static_cast<CThingCreatureBase*>(a);
        creature->SetCurrentAction(CCreatureAction_InterruptableMidAttack(*creature, *t));
    }
}
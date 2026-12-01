// CCreatureAction_InterruptableMidAttackAutoTurn::IsAbleToBeAttacked() const -- false while the attack evades all hits or causes recoil; otherwise true only when the action has no melee ability def
// Leaf: ?IsAbleToBeAttacked@CCreatureAction_InterruptableMidAttackAutoTurn@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0087C8B0, 74 bytes, `ret` (thiscall). Vftable slot 47 of CCreatureAction_InterruptableMidAttackAutoTurn (0x012778CC).
// Callees: the action's own virtual slots 45 (+0xb4, IsToEvadeAllHits @ 0x0087C880) and 46 (+0xb8, IsToCauseRecoil @ 0x0087C850),
//   then the ability def's virtual slot 1 (+4) when the temporary CDefPointer drops the last reference.
// NF566 (2026-12-01; NF554-1 slot-named row, bin hdr_new_slot): onto engine/CCreatureAction_InterruptableMidAttackAutoTurn.h
//   (FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACKAUTOTURN_VIRTUAL_MODEL, slot 47 public virtual const) over the KRAKEN_ROAR
//   CCombatActionBase (PMeleeAbilityDef +0xb8, the PASS30 by-value GetPMeleeAbility). Ego_r.pdb 0x0083FD40 / FableWin.pdb
//   ?IsAbleToBeAttacked@CCreatureAction_InterruptableMidAttackAutoTurn@@UBE_NXZ. Slot reading (NF563-2): Ego_r vftable 0x01087414 slot 47
//   is the same name; retail slots 46 (0x0087C850 IsToCauseRecoil) and 48 (0x00692660 IsPlayHitResponse) are agree_pdb. Second check
//   (NF542-2): Ego_r's twin makes the same three indirect calls (two own virtuals, then the def's release). Was the row-local
//   ?IsAbleToBeAttacked@CCreatureAction_InterruptableMidAttackAutoTurn@@QBE_NXZ.
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACKAUTOTURN_VIRTUAL_MODEL
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_INTERRUPTABLE_AUTOTURN_PASS30
#include "engine/CCreatureAction_InterruptableMidAttackAutoTurn.h"

bool CCreatureAction_InterruptableMidAttackAutoTurn::IsAbleToBeAttacked() const
{
    if (IsToEvadeAllHits() || IsToCauseRecoil())
        return false;
    bool hasAbility = !GetPMeleeAbility().IsNull();
    return hasAbility ? false : true;
}

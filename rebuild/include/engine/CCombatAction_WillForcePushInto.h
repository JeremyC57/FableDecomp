#ifndef FABLE_ENGINE_CCOMBATACTION_WILLFORCEPUSHINTO_H
#define FABLE_ENGINE_CCOMBATACTION_WILLFORCEPUSHINTO_H
// New header (chunk 2017, row 0x00974110 CAIStateGroup_JackOfBladesBase::Summon). RTTI .?AVCCombatAction_WillForcePushInto@@ (vtable
// 0x012804FC) : CCombatActionBase, no own members (Ego_r size 300 = the Ego_r CCombatActionBase; retail 0x114). Constructor Ego_r.pdb
// ??0CCombatAction_WillForcePushInto@@QAE@AAVCThingCreatureBase@@@Z, inline: Summon expands it (0x009745FE..0x0097464D: CCharString
// "SWORD_SWING", GetSoundPair, CCombatActionBase(owner, 150, ..) 0x00858030, the vtable store); its out-of-line COMDAT is the landed
// 0x008C38B0. Implicit destructor (Summon destroys the temporary with ~CCombatActionBase 0x0062E900). Needs
// FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR.
#include "engine/CCombatActionBase.h"
class CThingCreatureBase;
class CCombatAction_WillForcePushInto : public CCombatActionBase {
public:
    CCombatAction_WillForcePushInto(CThingCreatureBase& owner) : CCombatActionBase(owner, 150, GetSoundPair(owner, "SWORD_SWING")) { }
#ifdef FABLE_RETAIL_CCOMBATACTION_WILLFORCEPUSHINTO_CLONE_INITIALISE
    // Opt-in (account C, 2026-12-25), off by default: the class's other two virtual functions, as in Ego_r.pdb and FableWin.pdb. Declarations only.
private:
    virtual CCreatureActionBase* Clone() const;                          // slot 11
public:
    virtual void Initialise();                                           // slot 12
#endif
#ifdef FABLE_RETAIL_CCOMBATACTION_WILLFORCEPUSHINTO_FINISHACTION
    // NF93 opt-in (round 8, q11261 / q11262 row 0x008C2980): Ego_r.pdb / FableWin.pdb ?FinishAction@CCombatAction_WillForcePushInto@@UAEXXZ
    // (vtable slot 4, 0x008C2980). Declaration only: no layout change.
    virtual void FinishAction();                                         // slot 4, 0x008C2980
#endif
#ifdef FABLE_RETAIL_CCOMBATACTION_WILLFORCEPUSHINTO_ISTOFACETARGET
    // Opt-in (PLAN5 agent A, E3, round 20): declarations only, no layout change, off by default. Each overrides a virtual its base chain
    // declares (engine/CCreatureActionBase.h retail branch / engine/CCombatActionBase.h MELEE_OWN_VIRTUALS): no new slot.
    // 0x008C3910: ?IsToFaceTarget@CCombatAction_WillForcePushInto@@UBE_NXZ (FableWin.pdb), base CCombatActionBase::IsToFaceTarget
    // (MELEE_OWN_VIRTUALS, which the includer defines)
    virtual bool IsToFaceTarget() const;
#endif
};
#endif

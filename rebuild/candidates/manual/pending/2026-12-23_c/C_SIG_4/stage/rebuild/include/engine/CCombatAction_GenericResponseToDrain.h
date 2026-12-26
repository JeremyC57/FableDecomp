#ifndef FABLE_ENGINE_CCOMBATACTION_GENERICRESPONSETODRAIN_H
#define FABLE_ENGINE_CCOMBATACTION_GENERICRESPONSETODRAIN_H
#include "engine/CCombatActionBase.h"
// Original 0x3c04f; native constructor keeps the complete0x114 base.
class CCombatAction_GenericResponseToDrain : public CCombatActionBase {
public: CCombatAction_GenericResponseToDrain(CThingCreatureBase&,CThing&);
    virtual CCreatureActionBase* Clone() const;
#ifdef FABLE_RETAIL_VT_CCOMBATACTION_GENERICRESPONSETODRAIN
    // Opt-in (account C, 2026-12-26), off by default: with these two and FABLE_RETAIL_KRAKEN_ROAR the class table 0x0125B024 has Fable.exe's 81 slots. Declarations only (FableWin.pdb).
    virtual void Initialise();                                            // slot 12 0x008676A0
#ifndef FABLE_RETAIL_CCOMBATACTION_GENERICRESPONSETODRAIN_RTTI_DECLS
    virtual bool IsAbleToBeAttacked() const;                              // slot 47 0x0066A6D0
#endif
#endif
#ifdef FABLE_RETAIL_CCOMBATACTION_GENERICRESPONSETODRAIN_RTTI_DECLS
    // Opt-in (PLAN5 agent A, E3, round 20): declarations only, no layout change, off by default. Each overrides a virtual its base chain
    // declares (engine/CCreatureActionBase.h retail branch / engine/CCombatActionBase.h MELEE_OWN_VIRTUALS): no new slot.
    // 0x0066A6D0: ?IsAbleToBeAttacked@CCombatAction_GenericResponseToDrain@@UBE_NXZ (FableWin.pdb), base CCreatureActionBase::IsAbleToBeAttacked
    virtual bool IsAbleToBeAttacked() const;
#endif
};
FABLE_STATIC_ASSERT_AT(9, sizeof(CCombatAction_GenericResponseToDrain)==0x114);   // pinned to its pre-opt-in line: includers' text unchanged
#endif

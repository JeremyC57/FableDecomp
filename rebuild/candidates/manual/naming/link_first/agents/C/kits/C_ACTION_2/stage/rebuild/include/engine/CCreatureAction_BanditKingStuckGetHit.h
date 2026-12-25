#ifndef FABLE_ENGINE_CCREATUREACTION_BANDITKINGSTUCKGETHIT_H
#define FABLE_ENGINE_CCREATUREACTION_BANDITKINGSTUCKGETHIT_H
// CCreatureAction_BanditKingStuckGetHit (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x01281EE4, 81 slots: slot 0 the deleting destructor, FinishAction 4, Clone 11 and Initialise 12; the other slots are the base's.
// Names and order: FableWin.pdb class record; the names also in Ego_r.pdb. RTTI: CCreatureAction_BanditKingStuckGetHit : CCombatActionBase. Layout: PStuckEffect of Ego_r.pdb behind the base (0x114).
#ifndef FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE                                 // the base with its whole list of virtual functions
#endif
#include "engine/CCombatActionBase.h"
#include "engine/CIntelligentPointer.h"
class CThing;
class CCreatureAction_BanditKingStuckGetHit : public CCombatActionBase {
public:
    CCreatureAction_BanditKingStuckGetHit();                              // 0x008C91B0
    virtual CCreatureActionBase* Clone() const;    // slot 11, 0x008C9930
    virtual void Initialise();    // slot 12, 0x008C87A0
    virtual void FinishAction();    // slot 4, 0x008C91E0
    CIntelligentPointer<CThing> PStuckEffect;    // +0x114
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_BanditKingStuckGetHit) == 0x11c);
#endif

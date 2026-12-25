#ifndef FABLE_ENGINE_CCREATUREACTION_JACKGETUP_H
#define FABLE_ENGINE_CCREATUREACTION_JACKGETUP_H
// CCreatureAction_JackGetUp (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x0128039C, 81 slots: slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records. No member of its own.
#include "engine/CCombatActionBase.h"
class CThing; class CThingCreatureBase;
class CCreatureAction_JackGetUp : public CCombatActionBase {
public:
    CCreatureAction_JackGetUp(CThingCreatureBase& creature);   // 0x008C3810
    virtual CCreatureActionBase* Clone() const;   // slot 11 0x008C3BE0
    virtual bool IsToEvadeAllHits() const;   // slot 45 0x008C3890
    virtual void FinishAction();   // slot 4 0x008C1260
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_JackGetUp) == 0x114);
#endif

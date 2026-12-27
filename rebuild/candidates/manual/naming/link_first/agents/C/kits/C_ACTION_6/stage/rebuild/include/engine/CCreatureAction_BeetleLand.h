#ifndef FABLE_ENGINE_CCREATUREACTION_BEETLELAND_H
#define FABLE_ENGINE_CCREATUREACTION_BEETLELAND_H
// CCreatureAction_BeetleLand (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x01299734, 81 slots: slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records. No member of its own.
#include "engine/CCombatActionBase.h"
class CThing; class CThingCreatureBase;
class CCreatureAction_BeetleLand : public CCombatActionBase {
public:
    CCreatureAction_BeetleLand(CThingCreatureBase& creature);   // 0x00982C70
    virtual CCreatureActionBase* Clone() const;    // slot 11
protected:
    virtual void FinishAction();    // slot 4
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_BeetleLand) == 0x114);
#endif

#ifndef FABLE_ENGINE_CCREATUREACTION_CHARGESTRIKE_H
#define FABLE_ENGINE_CCREATUREACTION_CHARGESTRIKE_H
// CCreatureAction_ChargeStrike (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x0127B06C, 81 slots: slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records. No member of its own.
#include "engine/CCombatActionBase.h"
class CThing; class CThingCreatureBase;
class CCreatureAction_ChargeStrike : public CCombatActionBase {
public:
    CCreatureAction_ChargeStrike(CThingCreatureBase& owner, CThingCreatureBase& thing);   // 0x008B8500
    CCreatureAction_ChargeStrike();   // 0x008B8540
    virtual CCreatureActionBase* Clone() const;   // slot 11 0x008B8A90
    virtual void Initialise();   // slot 12 0x008B6950
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_ChargeStrike) == 0x114);
#endif

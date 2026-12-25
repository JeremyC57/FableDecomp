#ifndef FABLE_ENGINE_CCREATUREACTION_SHEATHETROPHY_H
#define FABLE_ENGINE_CCREATUREACTION_SHEATHETROPHY_H
// CCreatureAction_SheatheTrophy (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x0125FB14, 70 slots: slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records. No member of its own.
#include "engine/CCreatureAction_SheatheItemToInventory.h"
class CThing; class CThingCreatureBase;
class CCreatureAction_SheatheTrophy : public CCreatureAction_SheatheItemToInventory {
public:
    CCreatureAction_SheatheTrophy(CThingCreatureBase& creature) : CCreatureAction_SheatheItemToInventory(creature, 0, 0x3ea) { }
    virtual CCreatureActionBase* Clone() const;    // slot 11
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_SheatheTrophy) == 0xb0);
#endif

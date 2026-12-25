#ifndef FABLE_ENGINE_CCREATUREACTION_ALERTALLNEARBYTOTHING_H
#define FABLE_ENGINE_CCREATUREACTION_ALERTALLNEARBYTOTHING_H
// CCreatureAction_AlertAllNearbyToThing (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x012736A4, 70 slots: slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records. 
class CThingAICreature;
#include "engine/CCreatureActionBase.h"
class CThing; class CThingCreatureBase;
class CCreatureAction_AlertAllNearbyToThing : public CCreatureActionBase {
public:
    CCreatureAction_AlertAllNearbyToThing(CThingAICreature& owner, long radius, const CThing& thing);   // 0x00842370
    virtual CCreatureActionBase* Clone() const;   // slot 11 0x0084C800
    virtual void PerformAction();   // slot 3 0x0084A7E0
protected:
    long Radius;                      // +0xa8
    const CThing* Thing;              // +0xac
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_AlertAllNearbyToThing) == 0xb0);
#endif

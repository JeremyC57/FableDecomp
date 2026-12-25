#ifndef FABLE_ENGINE_CCREATUREACTION_GIVEMONEYTOTHING_H
#define FABLE_ENGINE_CCREATUREACTION_GIVEMONEYTOTHING_H
// CCreatureAction_GiveMoneyToThing (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x0127139C, 70 slots: slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records. Members: Ego_r.pdb.
#include "engine/CCreatureActionBase.h"
#include "engine/CIntelligentPointer.h"
class CThing; class CThingCreatureBase;
class CCreatureAction_GiveMoneyToThing : public CCreatureActionBase {
public:
    CCreatureAction_GiveMoneyToThing(CThingCreatureBase& creature, CThing& receiving_thing, long amount);   // 0x007ED450
    CCreatureAction_GiveMoneyToThing(const CCreatureAction_GiveMoneyToThing& other);   // 0x007ED700
    virtual void PerformAction();    // slot 3
    virtual CCreatureActionBase* Clone() const;    // slot 11
private:
    CIntelligentPointer<CThing> PReceivingThing;    // +0xA8
    long Amount;                                    // +0xB0
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_GiveMoneyToThing) == 0xb4);
#endif

#ifndef FABLE_ENGINE_CCREATUREACTION_PICKUPJUG_H
#define FABLE_ENGINE_CCREATUREACTION_PICKUPJUG_H
// CCreatureAction_PickUpJug (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x012963A4, 70 slots: slot 0 the deleting destructor, PerformAction 3 and Clone 11; the other slots are the base's.
// Names and order: FableWin.pdb class record; the names also in Ego_r.pdb. RTTI: CCreatureAction_PickUpJug : CCreatureAction_PickUpThingAtTable. Layout: no member of its own (Ego_r.pdb).
#include "engine/CCreatureAction_Tankard.h"    // the base class
class CThing;
class CCreatureAction_PickUpJug : public CCreatureAction_PickUpThingAtTable {
public:
    virtual void PerformAction();    // slot 3, 0x0084A180
    virtual CCreatureActionBase* Clone() const;    // slot 11, 0x009680D0
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_PickUpJug) == 0xb4);
#endif

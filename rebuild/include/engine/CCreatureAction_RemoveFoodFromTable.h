#ifndef FABLE_ENGINE_CCREATUREACTION_REMOVEFOODFROMTABLE_H
#define FABLE_ENGINE_CCREATUREACTION_REMOVEFOODFROMTABLE_H
// CCreatureAction_RemoveFoodFromTable (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x0129007C, 70 slots: slot 0 the deleting destructor and Clone 11; the other slots are the base's.
// Names and order: FableWin.pdb class record; the names also in Ego_r.pdb. RTTI: CCreatureAction_RemoveFoodFromTable : CCreatureAction_PickUpThingAtTable. Layout: no member of its own (Ego_r.pdb).
#include "engine/CCreatureAction_Tankard.h"    // the base class
class CThing;
class CThingCreatureBase;
class CCreatureAction_RemoveFoodFromTable : public CCreatureAction_PickUpThingAtTable {
public:
    CCreatureAction_RemoveFoodFromTable(CThingCreatureBase& creature, CThing& food);    // 0x00922EE0
    virtual CCreatureActionBase* Clone() const;    // slot 11, 0x00923BB0
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_RemoveFoodFromTable) == 0xb4);
#endif

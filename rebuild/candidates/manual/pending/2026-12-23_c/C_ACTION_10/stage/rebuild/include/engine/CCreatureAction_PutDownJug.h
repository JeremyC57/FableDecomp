#ifndef FABLE_ENGINE_CCREATUREACTION_PUTDOWNJUG_H
#define FABLE_ENGINE_CCREATUREACTION_PUTDOWNJUG_H
// CCreatureAction_PutDownJug (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x012964DC, 70 slots: slot 0 the deleting destructor, PerformAction 3 and Clone 11; the other slots are the base's.
// Names and order: FableWin.pdb class record; the names also in Ego_r.pdb. RTTI: CCreatureAction_PutDownJug : CCreatureAction_PutDownThingAtTable. Layout: no member of its own.
#include "engine/CCreatureAction_Tankard.h"    // the base class
class CCreatureAction_PutDownJug : public CCreatureAction_PutDownThingAtTable {
public:
#ifdef FABLE_RETAIL_CCREATUREACTION_PUTDOWNJUG_INLINE_CTOR
    // Off by default. FableWin.pdb ??0CCreatureAction_PutDownJug@@QAE@AAVCThingCreatureBase@@@Z; expanded in place in 0x00967A20.
    CCreatureAction_PutDownJug(CThingCreatureBase& creature)
        : CCreatureAction_PutDownThingAtTable(creature, "PUT_EMPTY_JUG_ON_BAR", NCreatureMode::MODE_HOLD_JUG) { }
#endif
    virtual void PerformAction();    // slot 3, 0x0084A200
    virtual CCreatureActionBase* Clone() const;    // slot 11, 0x00968100
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_PutDownJug) == 0xac);
#endif

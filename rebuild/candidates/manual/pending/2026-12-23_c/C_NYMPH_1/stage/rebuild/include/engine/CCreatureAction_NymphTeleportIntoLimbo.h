#ifndef FABLE_ENGINE_CCREATUREACTION_NYMPHTELEPORTINTOLIMBO_H
#define FABLE_ENGINE_CCREATUREACTION_NYMPHTELEPORTINTOLIMBO_H
// CCreatureAction_NymphTeleportIntoLimbo (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x012828A4, 82 slots. Slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records. Layout: CCombatActionBase is 0x114 bytes in Fable.exe (0x12C in Ego_r.pdb).
#include "engine/CCreatureAction_NymphTeleportLimboBase.h"
class CThing; class CThingCreatureBase; class CThingGameObject;
class CCreatureAction_NymphTeleportIntoLimbo : public CCreatureAction_NymphTeleportLimboBase {
public:
    CCreatureAction_NymphTeleportIntoLimbo(CThingCreatureBase& owner);   // 0x008CA800
    virtual void PerformAction();    // slot 3
    virtual CCreatureActionBase* Clone() const;    // slot 11
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_NymphTeleportIntoLimbo) == 0x114);
#endif

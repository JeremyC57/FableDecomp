#ifndef FABLE_ENGINE_CCREATUREACTION_NYMPHTELEPORTOUTOFLIMBO_H
#define FABLE_ENGINE_CCREATUREACTION_NYMPHTELEPORTOUTOFLIMBO_H
// CCreatureAction_NymphTeleportOutOfLimbo (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x01282A04, 81 slots. Slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records. Layout: CCombatActionBase is 0x114 bytes in Fable.exe (0x12C in Ego_r.pdb).
#include "engine/CCreatureAction_NymphTeleportLimboBase.h"
#include "engine/C3DVector.h"
class CThing; class CThingCreatureBase; class CThingGameObject;
class CCreatureAction_NymphTeleportOutOfLimbo : public CCreatureAction_NymphTeleportLimboBase {
public:
    CCreatureAction_NymphTeleportOutOfLimbo(CThingCreatureBase& owner, const C3DVector* newPos);   // 0x008CA860
    virtual CCreatureActionBase* Clone() const;    // slot 11
    virtual void Initialise();    // slot 12
#ifdef FABLE_RETAIL_CCREATUREACTION_NYMPHTELEPORTOUTOFLIMBO_CONSTRUCTORS
    CCreatureAction_NymphTeleportOutOfLimbo(const CCreatureAction_NymphTeleportOutOfLimbo& other);   // 0x008CAAD0
#endif
private:
    C3DVector NewPos;    // +0x114
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_NymphTeleportOutOfLimbo) == 0x120);
#endif

#ifndef FABLE_ENGINE_CCREATUREACTION_DRAGONFIREBEAMOUTOF_H
#define FABLE_ENGINE_CCREATUREACTION_DRAGONFIREBEAMOUTOF_H
// CCreatureAction_DragonFireBeamOutOf (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x01286EE4, 81 slots: slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records. No member of its own.
#include "engine/CCombatActionBase.h"
class CThing; class CThingCreatureBase;
class CCreatureAction_DragonFireBeamOutOf : public CCombatActionBase {
public:
    CCreatureAction_DragonFireBeamOutOf(CThingCreatureBase& creature);   // 0x008E4A60
    virtual CCreatureActionBase* Clone() const;   // slot 11 0x008E5130
    virtual void Initialise();   // slot 12 0x008F42A0
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_DragonFireBeamOutOf) == 0x114);
#endif

#ifndef FABLE_ENGINE_CCREATUREACTION_TENTACLEIDLE_H
#define FABLE_ENGINE_CCREATUREACTION_TENTACLEIDLE_H
// CCreatureAction_TentacleIdle (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x01284DAC, 81 slots: slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records. No member of its own.
#include "engine/CCombatActionBase.h"
class CThing; class CThingCreatureBase;
class CCreatureAction_TentacleIdle : public CCombatActionBase {
public:
#ifdef FABLE_RETAIL_CCREATUREACTION_TENTACLEIDLE_INLINE_CTOR
    CCreatureAction_TentacleIdle(CThingCreatureBase& creature) : CCombatActionBase(creature, 50, CSoundPair()) { }
#else
    CCreatureAction_TentacleIdle(CThingCreatureBase& creature);   // 0x008CF920
#endif
    virtual void Initialise();                                           // slot 12 0x008CF2A0
    virtual CCreatureActionBase* Clone() const;                          // slot 11 0x008CFB40
    virtual bool IsUsingAnimationMovement() const;                       // slot 57 0x008CF960
    virtual bool IsMovementUsingPhysics() const;                         // slot 59 0x008CF970
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_TentacleIdle) == 0x114);
#endif

#ifndef FABLE_ENGINE_CCREATUREACTION_TENTACLESTRIKEOUTOF_H
#define FABLE_ENGINE_CCREATUREACTION_TENTACLESTRIKEOUTOF_H
// CCreatureAction_TentacleStrikeOutOf (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x0128503C, 81 slots: slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records. No member of its own.
#include "engine/CCombatActionBase.h"
class CThing; class CThingCreatureBase;
class CCreatureAction_TentacleStrikeOutOf : public CCombatActionBase {
public:
#ifdef FABLE_RETAIL_CCREATUREACTION_TENTACLESTRIKEOUTOF_INLINE_CTOR
    CCreatureAction_TentacleStrikeOutOf(CThingCreatureBase& creature) : CCombatActionBase(creature, 250, CSoundPair()) { }
#else
    CCreatureAction_TentacleStrikeOutOf(CThingCreatureBase& creature);   // 0x008CFA10
#endif
    virtual CCreatureActionBase* Clone() const;                          // slot 11 0x008CFBD0
    virtual void Initialise();                                           // slot 12 0x008CF540
    virtual bool IsToEvadeAllHits() const;                               // slot 45 0x008CFA50
    virtual bool IsUsingAnimationMovement() const;                       // slot 57 0x008CFA60
    virtual bool IsMovementUsingPhysics() const;                         // slot 59 0x008CFA70
    virtual bool IsOverrideableByActionOfSamePriority() const;           // slot 24 0x008CFA80
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_TentacleStrikeOutOf) == 0x114);
#endif

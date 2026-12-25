#ifndef FABLE_ENGINE_CCREATUREACTION_TENTACLESTRIKELOOP_H
#define FABLE_ENGINE_CCREATUREACTION_TENTACLESTRIKELOOP_H
// CCreatureAction_TentacleStrikeLoop (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x01284EF4, 81 slots: slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records. Members: Ego_r.pdb.
#include "engine/CCombatActionBase.h"
class CThing; class CThingCreatureBase;
class CCreatureAction_TentacleStrikeLoop : public CCombatActionBase {
public:
#ifdef FABLE_RETAIL_CCREATUREACTION_TENTACLESTRIKELOOP_INLINE_CTOR
    CCreatureAction_TentacleStrikeLoop(CThingCreatureBase& creature, long start_tick = -1) : CCombatActionBase(creature, 150, CSoundPair()), StartTick(start_tick), Interrupt(false), StartHealth(0.0f) { }
#else
    CCreatureAction_TentacleStrikeLoop(CThingCreatureBase& creature, long start_tick = -1);   // 0x008CF990
#endif
    virtual CCreatureActionBase* Clone() const;                          // slot 11 0x008CFB70
    virtual void Initialise();                                           // slot 12 0x008CF370
    virtual void FrameUpdate();                                          // slot 56 0x008CF460
    virtual void FinishAction();                                         // slot 4 0x008CF7D0
    virtual bool IsUsingAnimationMovement() const;                       // slot 57 0x008CF9E0
    virtual bool IsMovementUsingPhysics() const;                         // slot 59 0x008CF9F0
private:
    long StartTick;                                             // +0x114
    bool Interrupt;                                             // +0x118
    float StartHealth;                                          // +0x11c
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_TentacleStrikeLoop) == 0x120);
#endif

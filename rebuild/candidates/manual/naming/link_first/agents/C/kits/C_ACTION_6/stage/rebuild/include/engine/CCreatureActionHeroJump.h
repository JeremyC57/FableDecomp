#ifndef FABLE_ENGINE_CCREATUREACTIONHEROJUMP_H
#define FABLE_ENGINE_CCREATUREACTIONHEROJUMP_H
// CCreatureActionHeroJump (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x012766A4, 81 slots: slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records. No member of its own.
#include "engine/CCombatActionBase.h"
class CThing; class CThingCreatureBase;
class CCreatureActionHeroJump : public CCombatActionBase {
public:
    CCreatureActionHeroJump(CThingCreatureBase& creature);   // 0x0085BB60
    virtual bool IsClearingMovementVector() const;
    virtual bool IsPreventingNormalMovement() const;
    virtual CCreatureActionBase* Clone() const;    // slot 11
    virtual void Initialise();    // slot 12
    virtual void FinishAction();    // slot 4
    virtual void FrameUpdate();    // slot 13
};
FABLE_STATIC_ASSERT(sizeof(CCreatureActionHeroJump) == 0x114);
#endif

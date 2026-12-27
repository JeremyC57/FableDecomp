#ifndef FABLE_ENGINE_CCREATUREACTION_BESTUNNED_H
#define FABLE_ENGINE_CCREATUREACTION_BESTUNNED_H
// CCreatureAction_BeStunned (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x01276E24, 70 slots: slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records. 
#include "engine/CCreatureActionBase.h"
class CThing; class CThingCreatureBase;
class CCreatureAction_BeStunned : public CCreatureActionBase {
public:
    CCreatureAction_BeStunned(CThingCreatureBase& owner, bool stunnedByHero);   // 0x00865940
    virtual CCreatureActionBase* Clone() const;   // slot 11 0x00868390
    virtual long GetAnimDelayTime() const;   // slot 6 0x008659E0
    virtual long GetAnimationTransitionInTime() const;   // slot 8 0x008659D0
    virtual void Initialise();   // slot 12 0x008EDA10
    virtual void OnAnimationLoaded();   // slot 68 0x008ED6E0
    virtual void PerformAction();   // slot 3 0x008659C0
protected:
    bool Flip;    // +0xa8
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_BeStunned) == 0xac);
#endif

#ifndef FABLE_ENGINE_CCREATUREACTION_WASPQUEENDIE_H
#define FABLE_ENGINE_CCREATUREACTION_WASPQUEENDIE_H
// CCreatureAction_WaspQueenDie (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x01280D84, 82 slots: slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records. LoopNum: both.
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
class CThing; class CThingCreatureBase;
class CCreatureAction_WaspQueenDie : public CCombatActionBase {
public:
    CCreatureAction_WaspQueenDie(CThingCreatureBase& creature, long loop_num)   // 0x008C5B30, FableWin.pdb: inline
        : CCombatActionBase(creature, 250, CSoundPair())
        , LoopNum(loop_num)
    {
    }
    virtual CCreatureActionBase* Clone() const;   // slot 11 0x008C5E90
    virtual bool HasFrameUpdate() const;   // slot 81 0x008C5B70
    virtual void FinishAction();   // slot 4 0x008C5370
    virtual void FrameUpdate();   // slot 56 0x008C3F20
    virtual void Initialise();   // slot 12 0x008C3E50
protected:
    long LoopNum;    // +0x114
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_WaspQueenDie) == 0x118);
#endif

#ifndef FABLE_ENGINE_CCREATUREACTION_FIREMISSILETEST_H
#define FABLE_ENGINE_CCREATUREACTION_FIREMISSILETEST_H
// CCreatureAction_FireMissileTest (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x01285544, 70 slots: slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records. 
#include "engine/CCreatureActionBase.h"
#include "engine/CIntelligentPointer.h"
class CThing; class CThingCreatureBase;
class CCreatureAction_FireMissileTest : public CCreatureActionBase {
public:
    CCreatureAction_FireMissileTest(CThingCreatureBase& owner, const CThing& target, long globalIndex, const CAnimationEntry& animation, float speed, long c, long d);   // 0x008D5200
    CCreatureAction_FireMissileTest(CThingCreatureBase& owner, long globalIndex, const CAnimationEntry& animation, float speed, long c, long d);   // 0x008D5280
    virtual CCreatureActionBase* Clone() const;   // slot 11 0x008D63C0
    virtual void PerformAction();   // slot 3 0x008D5970
protected:
    CIntelligentPointer<const CThing> PTarget;    // +0xa8
    long GlobalIndex;                             // +0xb0
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_FireMissileTest) == 0xb4);
#endif

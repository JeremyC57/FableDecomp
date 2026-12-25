#ifndef FABLE_ENGINE_CCREATUREACTION_CASTWILLRECLAIMUNDEADFOLLOWER_H
#define FABLE_ENGINE_CCREATUREACTION_CASTWILLRECLAIMUNDEADFOLLOWER_H
// CCreatureAction_CastWillReclaimUndeadFollower (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x0127D5BC, 81 slots. Slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records. Layout: CCombatActionBase is 0x114 bytes in Fable.exe (0x12C in Ego_r.pdb).
#include "engine/CCombatActionBase.h"
class CThing; class CThingCreatureBase; class CThingGameObject;
class CCreatureAction_CastWillReclaimUndeadFollower : public CCombatActionBase {
public:
    CCreatureAction_CastWillReclaimUndeadFollower(CThingCreatureBase& owner, CThingGameObject& follower);   // 0x008BC5E0
    virtual void PerformAction();    // slot 3
    virtual CCreatureActionBase* Clone() const;    // slot 11
#ifdef FABLE_RETAIL_CCREATUREACTION_CASTWILLRECLAIMUNDEADFOLLOWER_CONSTRUCTORS
    CCreatureAction_CastWillReclaimUndeadFollower(const CCreatureAction_CastWillReclaimUndeadFollower& other);   // 0x008BE820
#endif
private:
    CIntelligentPointer<CThingGameObject> PUndeadFollower;    // +0x114
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_CastWillReclaimUndeadFollower) == 0x11c);
#endif

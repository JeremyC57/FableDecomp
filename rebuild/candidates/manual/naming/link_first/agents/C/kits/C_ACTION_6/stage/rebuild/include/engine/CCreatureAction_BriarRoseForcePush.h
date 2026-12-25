#ifndef FABLE_ENGINE_CCREATUREACTION_BRIARROSEFORCEPUSH_H
#define FABLE_ENGINE_CCREATUREACTION_BRIARROSEFORCEPUSH_H
// CCreatureAction_BriarRoseForcePush (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x01294CD4, 81 slots: slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records. Members: Ego_r.pdb.
#include "engine/CCombatActionBase.h"
#include "engine/CIntelligentPointer.h"
class CThing; class CThingCreatureBase;
class CCreatureAction_BriarRoseForcePush : public CCombatActionBase {
public:
    CCreatureAction_BriarRoseForcePush(CThingCreatureBase& creature, CThingCreatureBase& enemy);   // 0x009572A0
    CCreatureAction_BriarRoseForcePush(const CCreatureAction_BriarRoseForcePush& other);   // 0x00957480
    virtual void PerformAction();    // slot 3
    virtual CCreatureActionBase* Clone() const;    // slot 11
    virtual void Initialise();    // slot 12
private:
    CIntelligentPointer<CThingCreatureBase> PEnemy;    // +0x114
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_BriarRoseForcePush) == 0x11c);
#endif

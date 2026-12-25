#ifndef FABLE_ENGINE_CCREATUREACTION_SUMMONERSUMMONOUTOF_H
#define FABLE_ENGINE_CCREATUREACTION_SUMMONERSUMMONOUTOF_H
// CCreatureAction_SummonerSummonOutOf (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x01282F8C, 81 slots: slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records. No member of its own.
#include "engine/CCombatActionBase.h"
class CThing; class CThingCreatureBase;
class CCreatureAction_SummonerSummonOutOf : public CCombatActionBase {
public:
    CCreatureAction_SummonerSummonOutOf(CThingCreatureBase& creature);   // 0x008CBD50
    virtual CCreatureActionBase* Clone() const;                          // slot 11 0x008CC570
    virtual void Initialise();                                           // slot 12 0x008CB120
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_SummonerSummonOutOf) == 0x114);
#endif

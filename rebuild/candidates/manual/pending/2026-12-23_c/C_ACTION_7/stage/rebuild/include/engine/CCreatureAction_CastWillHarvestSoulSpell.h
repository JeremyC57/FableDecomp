#ifndef FABLE_ENGINE_CCREATUREACTION_CASTWILLHARVESTSOULSPELL_H
#define FABLE_ENGINE_CCREATUREACTION_CASTWILLHARVESTSOULSPELL_H
// CCreatureAction_CastWillHarvestSoulSpell (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x0127D2B4, 81 slots: slot 0 the deleting destructor; the own functions carry their slot below, the other slots are the base's.
// Names and order: FableWin.pdb and Ego_r.pdb class records. No member of its own.
#include "engine/CCombatActionBase.h"
class CThing; class CThingCreatureBase;
class CCreatureAction_CastWillHarvestSoulSpell : public CCombatActionBase {
public:
    CCreatureAction_CastWillHarvestSoulSpell(CThingCreatureBase& creature, CThing& target);   // 0x008BC0C0
    virtual CCreatureActionBase* Clone() const;   // slot 11 0x008BE760
    virtual void PerformAction();   // slot 3 0x008BA970
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_CastWillHarvestSoulSpell) == 0x114);
#endif

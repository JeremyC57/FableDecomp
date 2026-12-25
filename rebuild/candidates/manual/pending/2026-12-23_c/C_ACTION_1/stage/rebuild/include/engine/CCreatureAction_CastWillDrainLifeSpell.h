#ifndef FABLE_ENGINE_CCREATUREACTION_CASTWILLDRAINLIFESPELL_H
#define FABLE_ENGINE_CCREATUREACTION_CASTWILLDRAINLIFESPELL_H
// CCreatureAction_CastWillDrainLifeSpell (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x012645EC, 81 slots: slot 0 the deleting destructor, PerformAction 3, Clone 11 and Initialise 12; the other slots are the base's.
// Names and order: FableWin.pdb class record; the names also in Ego_r.pdb. RTTI: CCreatureAction_CastWillDrainLifeSpell : CCombatActionBase. Layout: Level and DrainDefIndex of Ego_r.pdb behind the base (0x114).
#ifndef FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE                                 // the base with its whole list of virtual functions
#endif
#include "engine/CCombatActionBase.h"
class CThing;
class CCreatureAction_CastWillDrainLifeSpell : public CCombatActionBase {
public:
    CCreatureAction_CastWillDrainLifeSpell();    // 0x008BBB10
    CCreatureAction_CastWillDrainLifeSpell(CThingCreatureBase& owner, CThingCreatureBase* target, long level, long drainDefIndex);    // 0x008BBBA0
    virtual void Initialise();    // slot 12, 0x008B9400
    virtual void PerformAction();    // slot 3, 0x008BA7F0
    virtual CCreatureActionBase* Clone() const;    // slot 11, 0x006F8280
    long Level;            // +0x114
    long DrainDefIndex;    // +0x118
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_CastWillDrainLifeSpell) == 0x11c);
#endif

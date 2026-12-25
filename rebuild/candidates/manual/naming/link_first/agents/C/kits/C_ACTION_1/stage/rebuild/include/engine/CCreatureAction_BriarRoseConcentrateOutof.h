#ifndef FABLE_ENGINE_CCREATUREACTION_BRIARROSECONCENTRATEOUTOF_H
#define FABLE_ENGINE_CCREATUREACTION_BRIARROSECONCENTRATEOUTOF_H
// CCreatureAction_BriarRoseConcentrateOutof (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x01280BB4, 81 slots: slot 0 the deleting destructor, Clone 11 and Initialise 12; the other slots are the base's.
// Names and order: FableWin.pdb class record; the names also in Ego_r.pdb. RTTI: CCreatureAction_BriarRoseConcentrateOutof : CCreatureAction_CastWillDrainLifeSpell. Layout: no member of its own (Ego_r.pdb).
#ifndef FABLE_RETAIL_VT_CCREATUREACTION_CASTWILLDRAINLIFESPELL
#define FABLE_RETAIL_VT_CCREATUREACTION_CASTWILLDRAINLIFESPELL                                 // the base with its whole list of virtual functions
#endif
#include "engine/CCreatureAction_CastWillDrainLifeSpell.h"
class CThing;
class CCreatureAction_BriarRoseConcentrateOutof : public CCreatureAction_CastWillDrainLifeSpell {
public:
    CCreatureAction_BriarRoseConcentrateOutof(CThingCreatureBase& owner, CThingCreatureBase& target);    // 0x008C2CB0
    virtual CCreatureActionBase* Clone() const;    // slot 11, 0x008C3D60
    virtual void Initialise();    // slot 12, 0x008C1E00
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_BriarRoseConcentrateOutof) == 0x11c);
#endif

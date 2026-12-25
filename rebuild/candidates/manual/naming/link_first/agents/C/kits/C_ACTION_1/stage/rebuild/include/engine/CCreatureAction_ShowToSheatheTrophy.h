#ifndef FABLE_ENGINE_CCREATUREACTION_SHOWTOSHEATHETROPHY_H
#define FABLE_ENGINE_CCREATUREACTION_SHOWTOSHEATHETROPHY_H
// CCreatureAction_ShowToSheatheTrophy (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x0125F9F4, 70 slots: slot 0 the deleting destructor, FinishAction 4 and Clone 11; the other slots are the base's.
// Names and order: FableWin.pdb class record; the names also in Ego_r.pdb. RTTI: CCreatureAction_ShowToSheatheTrophy : CCreatureAction_ShowTrophy. Layout: no member of its own (Ego_r.pdb).
#ifndef FABLE_RETAIL_VT_CCREATUREACTION_SHOWTROPHY
#define FABLE_RETAIL_VT_CCREATUREACTION_SHOWTROPHY                                 // the base with its whole list of virtual functions
#endif
#include "engine/CCreatureAction_ShowTrophy.h"
class CThing;
class CCreatureAction_ShowToSheatheTrophy : public CCreatureAction_ShowTrophy {
public:
#ifdef FABLE_RETAIL_CCREATUREACTION_SHOWTOSHEATHETROPHY_INLINE_CTOR
    // Off by default. FableWin.pdb ??0CCreatureAction_ShowToSheatheTrophy@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVCCharString@@@Z; expanded in place in 0x006DD8F0.
    CCreatureAction_ShowToSheatheTrophy(CThingCreatureBase& creature, CThing& trophy, const CCharString& animation)
        : CCreatureAction_ShowTrophy(creature, trophy, animation, 1001) { }
#endif
    virtual void FinishAction();    // slot 4, 0x006DD980
    virtual CCreatureActionBase* Clone() const;    // slot 11, 0x006DFCB0
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_ShowToSheatheTrophy) == 0xc0);
#endif

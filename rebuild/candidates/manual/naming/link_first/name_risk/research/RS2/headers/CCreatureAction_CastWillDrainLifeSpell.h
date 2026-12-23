#ifndef FABLE_ENGINE_CCREATUREACTION_CASTWILLDRAINLIFESPELL_H
#define FABLE_ENGINE_CCREATUREACTION_CASTWILLDRAINLIFESPELL_H
// CCreatureAction_CastWillDrainLifeSpell: base class and virtual functions of FableWin.pdb's class record, members of Ego_r.pdb. Includers define what engine/CCombatActionBase.h needs first.
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CCreatureAction_CastWillDrainLifeSpell : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual void PerformAction();
    virtual CCreatureActionBase *Clone() const;

public:
    CCreatureAction_CastWillDrainLifeSpell(CThingCreatureBase &, CThingCreatureBase *, long, long);
    CCreatureAction_CastWillDrainLifeSpell(CThingCreatureBase &, CThingCreatureBase *);
    CCreatureAction_CastWillDrainLifeSpell();
    long Level;                                          // Ego_r.pdb +0x12C
    long DrainDefIndex;                                  // Ego_r.pdb +0x130
};
#endif

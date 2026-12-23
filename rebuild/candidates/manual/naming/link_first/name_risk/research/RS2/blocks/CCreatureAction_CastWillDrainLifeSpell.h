// CCreatureAction_CastWillDrainLifeSpell: class body of headers/CCreatureAction_CastWillDrainLifeSpell.h (complete header there)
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

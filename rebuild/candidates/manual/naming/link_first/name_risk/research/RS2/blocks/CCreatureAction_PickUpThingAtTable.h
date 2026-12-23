// CCreatureAction_PickUpThingAtTable: class body of headers/CCreatureAction_Tankard.h (complete header there)
class CCreatureAction_PickUpThingAtTable : public CCreatureActionBase {
// Functions the rows call on this class, as FableWin.pdb declares them.
public:
    CCreatureAction_PickUpThingAtTable(CThingCreatureBase &, CThing &, const CCharString &, NCreatureMode::EMode);
private:
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void PerformAction();
    virtual CCreatureActionBase *Clone() const;

public:
#ifdef FABLE_RETAIL_DRINK_FIXTURE_PASS27
public:
    CCreatureAction_PickUpThingAtTable(CThingCreatureBase&, CThing&, const CCharString&, NCreatureMode::EMode);
#endif
protected:
    CIntelligentPointer<CThing> PThingToPickUp;
private:
    NCreatureMode::EMode Mode;
};

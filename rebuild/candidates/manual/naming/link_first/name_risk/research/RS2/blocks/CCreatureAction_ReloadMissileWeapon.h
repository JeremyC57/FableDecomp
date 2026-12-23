// CCreatureAction_ReloadMissileWeapon: class body of headers/CCreatureAction_ReloadMissileWeapon.h (complete header there)
class CCreatureAction_ReloadMissileWeapon : public CCreatureActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void PerformAction();
    virtual void FinishAction();
    virtual CCreatureActionBase *Clone() const;

public:
    CCreatureAction_ReloadMissileWeapon(CThingCreatureBase& creature);
private:
    CIntelligentPointer<CThingObject> PAmmo;
};

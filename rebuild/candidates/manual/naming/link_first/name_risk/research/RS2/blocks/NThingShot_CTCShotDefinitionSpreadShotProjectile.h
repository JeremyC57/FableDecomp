// NThingShot::CTCShotDefinitionSpreadShotProjectile: class body of headers/NThingShot_CTCShotDefinitionSpreadShotProjectile.h (complete header there)
class CTCShotDefinitionSpreadShotProjectile : public CTCShotDefinitionProjectile {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
protected:
    virtual void InitMovement();

#ifdef FABLE_RETAIL_SPREAD_SHOT_CTOR_PASS33
public:
    CTCShotDefinitionSpreadShotProjectile(CThing&);
#endif
protected:
};

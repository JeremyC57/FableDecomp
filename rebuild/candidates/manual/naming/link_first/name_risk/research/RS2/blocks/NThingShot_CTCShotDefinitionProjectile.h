// NThingShot::CTCShotDefinitionProjectile: class body of headers/NThingShot_CTCShotDefinitionProjectilePredictive.h (complete header there)
class CTCShotDefinitionProjectile : public CTCShotDefinitionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
protected:
    virtual void InitMovement();
    virtual void UpdateMovement();

#ifdef FABLE_RETAIL_SHOT_PROJECTILE_CTOR_PASS33
public:
    CTCShotDefinitionProjectile(CThing&);
protected:
    CEnginePrimitiveHandle Line1;
#else
protected:
    unsigned char Line1[8]; // native9c, CEnginePrimitiveHandle
#endif
};

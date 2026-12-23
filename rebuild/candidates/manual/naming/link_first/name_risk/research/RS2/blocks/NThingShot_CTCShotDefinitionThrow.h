// NThingShot::CTCShotDefinitionThrow: class body of headers/NThingShot_CTCShotDefinitionThrowPredictive.h (complete header there)
class CTCShotDefinitionThrow : public CTCShotDefinitionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
protected:
    virtual void InitMovement();
    virtual void OnSubShotTrigger();

#ifdef FABLE_RETAIL_THROW_CTOR_PASS33
public:
    CTCShotDefinitionThrow(CThing&);
#endif
protected:
};

// NThingShot::CTCShotDefinitionQueenHornetShot: class body of headers/NThingShot_CTCShotDefinitionSpreadShotProjectile.h (complete header there)
class CTCShotDefinitionQueenHornetShot : public CTCShotDefinitionSpreadShotProjectile {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnCollision(ECollideType, const C3DVector &, const C3DVector &, CThing *);

public:
    CTCShotDefinitionQueenHornetShot(CThing&);
};

// CTCDegradableBase: class body of headers/CTCDegradableBase.h (complete header there)
class CTCDegradableBase : public CTCBase {
// Functions the rows call on this class, as FableWin.pdb declares them.
protected:
    CTCDegradableBase(CThing &);
private:
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void OnHitByMelee(const C3DVector &, const C3DVector &, CThing &);
    virtual void OnHitByShot(const C3DVector &, const C3DVector &, CThing &);
    virtual void OnHit(const C3DVector &, const C3DVector &);
protected:
    virtual void OnCreate();
    virtual void OnInitialActivate();

#ifdef FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
public:
static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return TCI_DEGRADABLE;}
#endif
#ifdef FABLE_RETAIL_GENERATOR_FRAME_PASS29
public:
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return TCI_DEGRADABLE;}
    bool IsFullyDegraded() const;
#endif
protected:
private:
    long                              LastWorldFrameHit;                 // +0x0c
    CDefPointer<const CDegradableDef> PDefinition;                       // +0x10
    const CDegradableInfo*            PCurrentDegradableInfo;            // +0x14
    CThingPhysical*                   PParentThingPhysical;              // +0x18
};

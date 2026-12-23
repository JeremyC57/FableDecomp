// CTCGatherPointBase: class body of headers/CTCGatherPointBase.h (complete header there)
class CTCGatherPointBase : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnInitialActivate();
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext &, bool);
    virtual bool IsPointInside(const C3DVector &) const = 0;
protected:
    virtual void Init();
    virtual void OnSerialiseLeaf(CPersistContext &);

public:
    CTCGatherPointBase(CThing&);                                         // 0x004E0AAB
    bool AddAsUser(const CThing&);
    void RemoveAsUser(const CThing&);
protected:
    std::vector<CIntelligentPointer<const CThing> > Users;               // +0x0c
    long MaxOccupation;                                                  // +0x18
};

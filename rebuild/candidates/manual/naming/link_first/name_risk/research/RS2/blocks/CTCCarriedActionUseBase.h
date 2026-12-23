// CTCCarriedActionUseBase: class body of headers/CTCCarriedActionUseFishingRod.h (complete header there)
class CTCCarriedActionUseBase:public CTCActionUseBase {
// Functions the rows call on this class, as FableWin.pdb declares them.
public:
    CTCCarriedActionUseBase(CThing &);
private:
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void OnActionUseInHand(CThing &);
public:};

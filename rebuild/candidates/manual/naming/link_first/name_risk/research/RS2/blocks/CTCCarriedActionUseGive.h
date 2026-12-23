// CTCCarriedActionUseGive: class body of headers/CTCCarriedActionUseGive.h (complete header there)
class CTCCarriedActionUseGive : public CTCCarriedActionUseBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnActionUse(CThing &);

public:
    CTCCarriedActionUseGive(CThing &);
};

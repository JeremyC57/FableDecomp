#ifndef FABLE_ENGINE_CTCCARRIEDACTIONUSEGIVE_H
#define FABLE_ENGINE_CTCCARRIEDACTIONUSEGIVE_H
// CTCCarriedActionUseGive: base class and virtual functions of FableWin.pdb's class record, members of Ego_r.pdb. Includers define what engine/CTCCarriedActionUseBase.h needs first.
#include "engine/CTCCarriedActionUseBase.h"
class CCharString; class CThing;
class CTCCarriedActionUseGive : public CTCCarriedActionUseBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnActionUse(CThing &);

public:
    CTCCarriedActionUseGive(CThing &);
};
#endif

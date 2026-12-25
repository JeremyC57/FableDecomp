#ifndef FABLE_ENGINE_CTCACTIONUSEBUYORSTEAL_H
#define FABLE_ENGINE_CTCACTIONUSEBUYORSTEAL_H
// CTCActionUseBuyOrSteal: base class and virtual functions of FableWin.pdb's class record, members of Ego_r.pdb.
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#ifndef FABLE_RETAIL_VT_CTCACTIONUSEBASE
#define FABLE_RETAIL_VT_CTCACTIONUSEBASE
#endif
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#ifndef FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#endif
#include "engine/CTCActionUseBase.h"
#include "engine/CIntelligentPointer.h"
class CCharString; class CThing;
class CTCActionUseBuyOrSteal : public CTCActionUseBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCActionUseBuyOrSteal();
    virtual void OnActionUse(CThing &);
    virtual void GlobalUpdate(bool);

public:
    CTCActionUseBuyOrSteal(CThing &);
private:
    CIntelligentPointer<CThing> PPerformer;                  // +0x14
    bool                        WaitingForConfirmation;      // +0x1c
};
#endif

#ifndef FABLE_ENGINE_CTCCARRIEDACTIONUSEFOOD_H
#define FABLE_ENGINE_CTCCARRIEDACTIONUSEFOOD_H
// CTCCarriedActionUseFood: base and virtual functions of FableWin.pdb's class record, members of Ego_r.pdb.
#include "rebuild_abi.h"
#ifndef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
#define FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
#endif
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#include "engine/CTCCarriedActionUseBase.h"
class CCharString; class CThing;
class CTCCarriedActionUseFood : public CTCCarriedActionUseBase {
// Every virtual function of the class, in the order of the FableWin.pdb class record.
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnActionUse(CThing &);
    virtual bool IsUsableWhileThingPerformingAction() const;
    CTCCarriedActionUseFood(CThing& argument);
};
#endif

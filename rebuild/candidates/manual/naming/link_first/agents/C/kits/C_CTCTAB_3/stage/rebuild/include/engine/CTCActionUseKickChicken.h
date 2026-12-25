#ifndef FABLE_ENGINE_CTCACTIONUSEKICKCHICKEN_H
#define FABLE_ENGINE_CTCACTIONUSEKICKCHICKEN_H
// CTCActionUseKickChicken: base and virtual functions of FableWin.pdb's class record, members of Ego_r.pdb.
#include "rebuild_abi.h"
#ifndef FABLE_RETAIL_VT_CTCACTIONUSEBASE
#define FABLE_RETAIL_VT_CTCACTIONUSEBASE
#endif
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#include "engine/CTCActionUseBase.h"
class CCharString; class CThing;
class CTCActionUseKickChicken : public CTCActionUseBase {
// Every virtual function of the class, in the order of the FableWin.pdb class record.
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnActionUse(CThing &);
    virtual bool IsToActuallyUseActionUseAsIntendedGoddammitWeReallyHaveGotOurselvesInAMess() const;
    CTCActionUseKickChicken(CThing& argument);
};
#endif

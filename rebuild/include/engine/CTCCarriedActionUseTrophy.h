#ifndef FABLE_ENGINE_CTCCARRIEDACTIONUSETROPHY_H
#define FABLE_ENGINE_CTCCARRIEDACTIONUSETROPHY_H
// CTCCarriedActionUseTrophy: base and virtual functions of FableWin.pdb's class record, members of Ego_r.pdb.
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
#include "engine/CTCCarriedActionUseWallMount.h"
class CCharString; class CThing;
class CTCCarriedActionUseTrophy : public CTCCarriedActionUseBase {
// Every virtual function of the class, in the order of the FableWin.pdb class record.
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnActionUse(CThing &);
    virtual void OnActionUseInHand(CThing &);
private:
    void OnActionUseCommon(CThing& user);                        // 0x007EDEE0 ?OnActionUseCommon@CTCCarriedActionUseTrophy@@AAEXAAVCThing@@@Z (Ego_r.pdb, FableWin.pdb)
public:
    CTCCarriedActionUseWallMount PTCCarriedActionUseWallMount;  // +0x14 (embedded)
    CTCCarriedActionUseTrophy(CThing& thing);
};
#endif

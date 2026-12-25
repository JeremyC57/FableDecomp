#ifndef FABLE_ENGINE_CTCCARRIEDACTIONUSEFISH_H
#define FABLE_ENGINE_CTCCARRIEDACTIONUSEFISH_H
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEFISH
#ifndef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
#define FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
#endif
#endif
// CTCCarriedActionUseFish : CTCCarriedActionUseBase (Ego_r.pdb / FableWin.pdb ?OnActionUse@CTCCarriedActionUseFish@@UAEXAAVCThing@@@Z, retail 0x007EDBE0; slot 28).
// Needs FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS where the row calls the base OnActionUse.
#include "engine/CTCCarriedActionUseBase.h"

#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEFISH
class CCharString; class CThing;
#endif
class CTCCarriedActionUseFish : public CTCCarriedActionUseBase {
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEFISH
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCCarriedActionUseFish(CThing &);
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnActionUse(CThing &);
    virtual void OnActionUseInHand(CThing &);
#endif
public:
protected:
    bool IsWallMountTargeted(const CThing& user) const;                  // ?IsWallMountTargeted@CTCCarriedActionUseFish@@IBE_NABVCThing@@@Z
public:
#ifndef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEFISH
    virtual void OnActionUse(CThing& user);                              // slot 28, 0x007EDBE0
#endif

};
FABLE_STATIC_ASSERT_AT(15, sizeof(CTCCarriedActionUseFish) == 20);
#endif

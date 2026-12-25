#ifndef FABLE_ENGINE_CTCCARRIEDACTIONUSESHOW_H
#define FABLE_ENGINE_CTCCARRIEDACTIONUSESHOW_H
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSESHOW
#ifndef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
#define FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
#endif
#endif
// CTCCarriedActionUseShow : CTCCarriedActionUseBase (Ego_r.pdb / FableWin.pdb ?OnActionUse@CTCCarriedActionUseShow@@UAEXAAVCThing@@@Z, retail 0x007ED870; slot 28).
// Needs FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS where the row calls the base OnActionUse.
#include "engine/CTCCarriedActionUseBase.h"

#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSESHOW
class CCharString; class CThing;
#endif
class CTCCarriedActionUseShow : public CTCCarriedActionUseBase {
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSESHOW
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCCarriedActionUseShow(CThing &);
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnActionUse(CThing &);
#endif
public:
#ifndef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSESHOW
    virtual void OnActionUse(CThing& user);                              // slot 28, 0x007ED870
#endif

};
FABLE_STATIC_ASSERT_AT(12, sizeof(CTCCarriedActionUseShow) == 20);
#endif

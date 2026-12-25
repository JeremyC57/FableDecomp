#ifndef FABLE_ENGINE_CTCCARRIEDACTIONUSEABILITY_H
#define FABLE_ENGINE_CTCCARRIEDACTIONUSEABILITY_H
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEABILITY
#ifndef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
#define FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
#endif
#endif
// CTCCarriedActionUseAbility : CTCCarriedActionUseBase (Ego_r.pdb / FableWin.pdb ?OnActionUse@CTCCarriedActionUseAbility@@UAEXAAVCThing@@@Z, retail 0x007F4D50; slot 28).
// Needs FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS where the row calls the base OnActionUse.
#include "engine/CTCCarriedActionUseBase.h"

#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEABILITY
class CCharString; class CThing;
#endif
class CTCCarriedActionUseAbility : public CTCCarriedActionUseBase {
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEABILITY
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCCarriedActionUseAbility(CThing &);
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnActionUse(CThing &);
#endif
public:
#ifndef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEABILITY
    virtual void OnActionUse(CThing& user);                              // slot 28, 0x007F4D50
#endif

};
FABLE_STATIC_ASSERT_AT(12, sizeof(CTCCarriedActionUseAbility) == 20);
#endif

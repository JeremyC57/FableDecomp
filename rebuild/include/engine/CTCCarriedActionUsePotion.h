#ifndef FABLE_ENGINE_CTCCARRIEDACTIONUSEPOTION_H
#define FABLE_ENGINE_CTCCARRIEDACTIONUSEPOTION_H
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEPOTION
#ifndef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
#define FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
#endif
#endif
// CTCCarriedActionUsePotion : CTCCarriedActionUseBase (Ego_r.pdb / FableWin.pdb ?OnActionUse@CTCCarriedActionUsePotion@@UAEXAAVCThing@@@Z, retail 0x007EDD60; slot 28).
// Needs FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS where the row calls the base OnActionUse.
#include "engine/CTCCarriedActionUseBase.h"

#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEPOTION
class CCharString; class CThing;
#endif
class CTCCarriedActionUsePotion : public CTCCarriedActionUseBase {
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEPOTION
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCCarriedActionUsePotion(CThing &);
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnActionUse(CThing &);
    virtual bool IsUsableWhileThingPerformingAction() const;
#endif
public:
#ifndef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEPOTION
    virtual void OnActionUse(CThing& user);                              // slot 28, 0x007EDD60
#endif

};
FABLE_STATIC_ASSERT_AT(12, sizeof(CTCCarriedActionUsePotion) == 20);
#endif

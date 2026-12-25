#ifndef FABLE_ENGINE_CTCCARRIEDACTIONUSEEXPRESSION_H
#define FABLE_ENGINE_CTCCARRIEDACTIONUSEEXPRESSION_H
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEEXPRESSION
#ifndef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
#define FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
#endif
#endif
// New header (agentC25, row 0x007EF200): Ego_r.pdb CTCCarriedActionUseExpression, 20 bytes (no members of its own), and its
// override ?OnActionUse@CTCCarriedActionUseExpression@@UAEXAAVCThing@@@Z (Ego_r 0x007E8CE0; retail 0x007EF200, vtable slot 28).
// Needs FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS (the base's virtual OnActionUse).
#include "engine/CTCCarriedActionUseBase.h"
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEEXPRESSION
class CCharString; class CThing;
#endif
class CTCCarriedActionUseExpression : public CTCCarriedActionUseBase {
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEEXPRESSION
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCCarriedActionUseExpression(CThing &);
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnActionUse(CThing &);
#endif
public:
#ifndef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEEXPRESSION
    virtual void OnActionUse(CThing& user);                              // slot 28, 0x007EF200
#endif
};
FABLE_STATIC_ASSERT_AT(11, sizeof(CTCCarriedActionUseExpression) == 20);
#endif

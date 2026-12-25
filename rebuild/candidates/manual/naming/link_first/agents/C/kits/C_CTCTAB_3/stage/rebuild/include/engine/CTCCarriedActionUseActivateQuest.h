#ifndef FABLE_ENGINE_CTCCARRIEDACTIONUSEACTIVATEQUEST_H
#define FABLE_ENGINE_CTCCARRIEDACTIONUSEACTIVATEQUEST_H
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEACTIVATEQUEST
#ifndef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
#define FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
#endif
#endif
// New header (agentC30, row 0x007B57C0): Ego_r.pdb CTCCarriedActionUseActivateQuest (no members of its own) and its override
// ?OnActionUse@CTCCarriedActionUseActivateQuest@@UAEXAAVCThing@@@Z (Ego_r 0x007B59A0 after GetSubDef<CActivateQuestDef> 0x007B5890 /
// CActivateQuestDef::Transfer 0x007B5950; retail 0x007B57C0 after GetSubDef<CActivateQuestDef> 0x007B5680, vtable slot 28 like the
// sibling CTCCarriedActionUseExpression 0x007EF200). Needs FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS.
#include "engine/CTCCarriedActionUseBase.h"
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEACTIVATEQUEST
class CCharString; class CThing;
#endif
class CTCCarriedActionUseActivateQuest : public CTCCarriedActionUseBase {
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEACTIVATEQUEST
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCCarriedActionUseActivateQuest(CThing &);
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnActionUse(CThing &);
#endif
public:
#ifndef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEACTIVATEQUEST
    virtual void OnActionUse(CThing& user);                              // slot 28, 0x007B57C0
#endif
};
FABLE_STATIC_ASSERT_AT(12, sizeof(CTCCarriedActionUseActivateQuest) == 20);
#endif

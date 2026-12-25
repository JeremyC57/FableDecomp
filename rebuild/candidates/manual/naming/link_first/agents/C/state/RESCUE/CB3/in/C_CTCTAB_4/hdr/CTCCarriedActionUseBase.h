#ifndef FABLE_ENGINE_CTCCARRIEDACTIONUSEBASE_H
#define FABLE_ENGINE_CTCCARRIEDACTIONUSEBASE_H
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
#ifndef FABLE_RETAIL_VT_CTCACTIONUSEBASE
#define FABLE_RETAIL_VT_CTCACTIONUSEBASE
#endif
#endif
// New header (agentC25, row 0x007EF200): Ego_r.pdb CTCCarriedActionUseBase, 20 bytes (struct_layouts_egor.tsv: no members of its
// own), the base of the carried-item action-use components (CTCCarriedActionUseLamp / Show / Expression ...). It derives the
// shared CTCActionUseBase (20 bytes; its OnActionUse slot 28 0x007EAB90 is the one the carried classes call as their base).
#include "engine/CTCActionUseBase.h"
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
class CThing; enum ETCInterfaceType;
#endif
class CTCCarriedActionUseBase : public CTCActionUseBase {
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCCarriedActionUseBase(CThing &);
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void OnActionUseInHand(CThing &);
private:
#endif
};
FABLE_STATIC_ASSERT_AT(9, sizeof(CTCCarriedActionUseBase) == 20);
#endif

#ifndef FABLE_ENGINE_CTCCARRIEDACTIONUSESPADE_H
#define FABLE_ENGINE_CTCCARRIEDACTIONUSESPADE_H
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSESPADE
#ifndef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
#define FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
#endif
#endif
#include "engine/CTCCarriedActionUseFishingRod.h"
#ifdef FABLE_RETAIL_CONTEXTSENSITIVEITEM_QUERY_PASS28
// Both PDBs and the retail 0x007F0300 entry. The shared carried-action
// base is in CTCCarriedActionUseFishingRod.h.
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSESPADE
class CCharString; class CThing;
#endif
class CTCCarriedActionUseSpade : public CTCCarriedActionUseBase {
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSESPADE
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCCarriedActionUseSpade(CThing &);
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnActionUse(CThing &);
    virtual void OnActionUseInHand(CThing &);
#endif
public:
    static bool FABLE_FASTCALL IsThingAbleToDig(const CThingCreatureBase&);
#ifdef FABLE_RETAIL_CTCCARRIEDACTIONUSESPADE_ONACTIONUSEINHAND
    // Opt-in (row 0x007F02F0): ?OnActionUseInHand@CTCCarriedActionUseSpade@@UAEXAAVCThing@@@Z, the slot-32 override (vftable 0x012406BC).
    // Both PDBs list it; declaration only, no layout change.
#ifndef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSESPADE
    virtual void OnActionUseInHand(CThing&);                             // 32 0x007F02F0
#endif
#endif
};
#endif
#endif

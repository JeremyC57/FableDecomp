#ifndef FABLE_ENGINE_CTCCARRIEDACTIONUSEFISHINGROD_H
#define FABLE_ENGINE_CTCCARRIEDACTIONUSEFISHINGROD_H
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEFISHINGROD
#ifndef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
#define FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEBASE
#endif
#ifndef FABLE_RETAIL_VT_CTCACTIONUSEBASE
#define FABLE_RETAIL_VT_CTCACTIONUSEBASE
#endif
#endif
#ifdef FABLE_RETAIL_CTCCARRIEDACTIONUSEFISHINGROD_PASS22
#include "engine/CTCActionUseBase.h"
class CThingCreatureBase;
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEFISHINGROD
#include "engine/CTCCarriedActionUseBase.h"              // the shared base class
#else
class CTCCarriedActionUseBase:public CTCActionUseBase {public:virtual void OnActionUseInHand(CThing&);};
#endif
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEFISHINGROD
class CCharString; class CThing;
#endif
class CTCCarriedActionUseFishingRod:public CTCCarriedActionUseBase {
#ifdef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEFISHINGROD
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCCarriedActionUseFishingRod(CThing &);
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnActionUse(CThing &);
    virtual void OnActionUseInHand(CThing &);
#endif
public:static bool FABLE_FASTCALL IsThingAbleToFish(const CThingCreatureBase&);
#ifdef FABLE_RETAIL_CTCCARRIEDACTIONUSEFISHINGROD_ONACTIONUSEINHAND
// Opt-in (row 0x007EFF70): ?OnActionUseInHand@CTCCarriedActionUseFishingRod@@UAEXAAVCThing@@@Z, the slot-32 override (vftable 0x01240634).
// Both PDBs list it; declaration only, no layout change.
#ifndef FABLE_RETAIL_VT_CTCCARRIEDACTIONUSEFISHINGROD
virtual void OnActionUseInHand(CThing&);                                 // 32 0x007EFF70
#endif
#endif
};
FABLE_STATIC_ASSERT_AT(10, sizeof(CTCCarriedActionUseFishingRod)==20);
#endif
#endif
// Retail opt-in (Codex pass22): both original bases,neither adds data; exact original static member and const reference.

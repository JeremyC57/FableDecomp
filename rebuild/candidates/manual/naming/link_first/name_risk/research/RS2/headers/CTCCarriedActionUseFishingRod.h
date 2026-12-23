#ifndef FABLE_ENGINE_CTCCARRIEDACTIONUSEFISHINGROD_H
#define FABLE_ENGINE_CTCCARRIEDACTIONUSEFISHINGROD_H
#ifdef FABLE_RETAIL_CTCCARRIEDACTIONUSEFISHINGROD_PASS22
#include "engine/CTCActionUseBase.h"
class CThingCreatureBase;
class CThing; enum ETCInterfaceType;
class CTCCarriedActionUseBase:public CTCActionUseBase {
// Functions the rows call on this class, as FableWin.pdb declares them.
public:
    CTCCarriedActionUseBase(CThing &);
private:
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void OnActionUseInHand(CThing &);
public:};
class CTCCarriedActionUseFishingRod:public CTCCarriedActionUseBase {
public:static bool FABLE_FASTCALL IsThingAbleToFish(const CThingCreatureBase&);
#ifdef FABLE_RETAIL_CTCCARRIEDACTIONUSEFISHINGROD_ONACTIONUSEINHAND
// Opt-in (row 0x007EFF70): ?OnActionUseInHand@CTCCarriedActionUseFishingRod@@UAEXAAVCThing@@@Z, the slot-32 override (vftable 0x01240634).
// Both PDBs list it; declaration only, no layout change.
virtual void OnActionUseInHand(CThing&);                                 // 32 0x007EFF70
#endif
};
FABLE_STATIC_ASSERT_AT(10, sizeof(CTCCarriedActionUseFishingRod)==20);
#endif
#endif
// Retail opt-in (Codex pass22): both original bases,neither adds data; exact original static member and const reference.

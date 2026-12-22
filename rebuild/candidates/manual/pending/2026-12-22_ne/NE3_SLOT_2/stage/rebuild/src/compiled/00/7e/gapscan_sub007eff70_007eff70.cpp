// CTCCarriedActionUseFishingRod::OnActionUseInHand(CThing&) -- empty: overrides the base use-in-hand action
// Leaf: ?OnActionUseInHand@CTCCarriedActionUseFishingRod@@UAEXAAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007EFF70, thiscall.
// Identity: slot 32 of the class's retail RTTI vftable 0x01240634; Ego_r.pdb and FableWin.pdb both list the method, and the class tables of both
//   donors hold it at the matching slot. The body has byte-identical twins elsewhere; the slot separates them.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS
#define FABLE_RETAIL_CTCCARRIEDACTIONUSEFISHINGROD_PASS22
#define FABLE_RETAIL_CTCCARRIEDACTIONUSEFISHINGROD_ONACTIONUSEINHAND
#include "engine/CTCCarriedActionUseFishingRod.h"

void CTCCarriedActionUseFishingRod::OnActionUseInHand(CThing&)
{
}

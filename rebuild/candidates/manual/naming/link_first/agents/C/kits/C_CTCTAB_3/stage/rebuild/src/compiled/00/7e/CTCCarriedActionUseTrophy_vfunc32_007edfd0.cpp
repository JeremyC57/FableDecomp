// CTCCarriedActionUseTrophy::OnActionUseInHand(CThing& user) -- runs the base's use handler, then the trophy's shared one
// Leaf: ?OnActionUseInHand@CTCCarriedActionUseTrophy@@UAEXAAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007EDFD0, length 27 bytes; slot 32 of the class table 0x0123FEF4.
// Name: FableWin.pdb and the class table (slot 32 behind IsToActuallyUse...). Callees: CTCActionUseBase::OnActionUse 0x007EAB90 (`ret 4`, called on the
// base by name), CTCCarriedActionUseTrophy::OnActionUseCommon 0x007EDEE0. Same bytes as OnActionUse in slot 28 (0x007EDFB0).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/CTCCarriedActionUseTrophy.h"
void CTCCarriedActionUseTrophy::OnActionUseInHand(CThing& user)
{
    CTCActionUseBase::OnActionUse(user);
    OnActionUseCommon(user);
}

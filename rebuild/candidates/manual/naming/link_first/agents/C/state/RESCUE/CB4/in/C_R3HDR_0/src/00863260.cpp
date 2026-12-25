// CThingBodyReorienter::SetStillCheckingForReorientationAngle(bool) -- stores StillCheckingForNewBodyReorientationAngle (+0x08)
// Leaf: ?SetStillCheckingForReorientationAngle@CThingBodyReorienter@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00863260. Its callers 0x006622D0 and 0x00836260 pass the thing's BodyReorienter.
// Name: Ego_r.pdb 0x00832050 and FableWin.pdb 0x028341E0; in both it stands directly after IsUpdateNeeded, as here after 0x00863250.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGBODYREORIENTER_STILLCHECKING
#include "engine/CThingBodyReorienter.h"

void CThingBodyReorienter::SetStillCheckingForReorientationAngle(bool checking)
{
    StillCheckingForNewBodyReorientationAngle = checking;
}

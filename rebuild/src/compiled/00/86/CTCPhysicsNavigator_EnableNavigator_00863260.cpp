// CThingBodyReorienter::SetStillCheckingForReorientationAngle(bool checking)
// Leaf: ?SetStillCheckingForReorientationAngle@CThingBodyReorienter@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00863260.
#define FABLE_RETAIL_CTHINGBODYREORIENTER_SETSTILLCHECKINGFORREORIENTATIONANGLE_ONE
#include "engine/CThingBodyReorienter.h"

void CThingBodyReorienter::SetStillCheckingForReorientationAngle(bool checking)
{
    StillCheckingForNewBodyReorientationAngle = checking;
}

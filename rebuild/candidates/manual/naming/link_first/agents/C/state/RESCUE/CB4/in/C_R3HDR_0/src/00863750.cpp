// CThingBodyReorienter::CThingBodyReorienter(CThing& body) -- take the body, clear the reorientation state and the list of possible intersecting things
// Leaf: ??0CThingBodyReorienter@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00863750, length 53 bytes (+ int3 padding). No callees; the global byte at 0x0137573C.
// Name: Ego_r.pdb 0x00832B70 / FableWin.pdb 0x02833FF0. Callers: CThingCreatureBase::SetBodyReorienterActive 0x00663490 (operator new(0x28))
// and 0x00835FD0. Members as in Ego_r.pdb; the vector has 12 bytes in retail, so Body is at +0x24.
// Shape: the vector's inline constructor writes its three zeros first; the other members are body assignments, in the source order
// Body, BodyReorientationDone, ReorientingBody, StillChecking..., FinalReorientationAngleXY, HasPossibleIntersectingThings,
// HaveFinalReorientationAngle, ReorientationCount, RotationDirection. The global is compared with the zero register (`sete dl`).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGBODYREORIENTER_CTOR
#include "engine/CThingBodyReorienter.h"
extern unsigned char g_trackingDisabled;            // 0x0137573C

CThingBodyReorienter::CThingBodyReorienter(CThing& body)
{
    Body = &body;
    BodyReorientationDone = g_trackingDisabled == 0;
    ReorientingBody = false;
    StillCheckingForNewBodyReorientationAngle = false;
    FinalReorientationAngleXY = 0.0f;
    HasPossibleIntersectingThings = false;
    HaveFinalReorientationAngle = false;
    ReorientationCount = 0;
    RotationDirection = RD_NULL;
}

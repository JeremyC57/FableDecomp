// CThingBodyReorienter::CThingBodyReorienter(CThing&) -- nothing found yet, no direction; the list of the things that may stand in the way is empty
// Leaf: ??0CThingBodyReorienter@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00863750, length 53 bytes (+ int3 padding). No callees; the global byte at 0x0137573C.
// The chunk label "CInputProcessJumpingAndRolling::Init" is propagated; `mov eax,ecx` first and `ret 4` with `this` in eax is a constructor.
// Shape: the three words are a member record cleared by its inline constructor (plain initialisers or body stores let the
// lane hoist the owner store above them; retail stores the zeros first), the owner pointer a body assignment; one zero register
// (ecx) feeds every clear; the global is compared against it (`cmp byte ptr [g],cl ; sete dl`) and the
// result byte stored at +0; the body stores follow the source order +0, +1, +8, +0xc, +0x14, +9, +4, +0x10.
#define FABLE_RETAIL_CTHINGBODYREORIENTER_CTOR_ONE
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

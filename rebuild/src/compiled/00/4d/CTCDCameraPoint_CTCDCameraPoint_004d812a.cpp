// CTCDCameraPoint::CTCDCameraPoint(CThing& thing) -- thing-component constructor: the CTCDriverBase base, then the members zeroed
// Leaf: ??0CTCDCameraPoint@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D812A, 38 bytes, thiscall, `ret 4` (size-optimised module).
// Identity (proven): stores vtable 0x0123EC3C (RTTI .?AVCTCDCameraPoint@@); the zeroed members match Ego_r.pdb CTCDCameraPoint; its caller is the component allocator 0x004DAFCA (catalogued CTCDCameraPoint::Alloc); the base constructor 0x00771200 is bound ??0CTCDriverBase@@QAE@AAVCThing@@@Z.
// Callees: CTCDriverBase::CTCDriverBase(CThing&) 0x00771200.
// Shape (family M095, representative 0x004D43B9): `: CTCDriverBase(thing), CutInto(false), CutOutOf(false), TestAngleBeforeActivation(false), Type(CAMERA_POINT_TYPE_NONE) {}` (the landed CTCGold 0x007CBDA0 model);
//   `optimize("s")`: the thing reference pushed straight from its slot.
#include "engine/CTCDCameraPoint.h"
#pragma optimize("s", on)

CTCDCameraPoint::CTCDCameraPoint(CThing& thing)
    : CTCDriverBase(thing), CutInto(false), CutOutOf(false), TestAngleBeforeActivation(false), Type(static_cast<ECameraPointType>(0))
{
}

// CThingPhysical::ApplyAcceleration(const C3DVector&) -- forward to the thing's physics component (PhysicsTC, +0x60)
// Leaf: ?ApplyAcceleration@CThingPhysical@@QAEXABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A4DC0, 8 bytes: `mov ecx,[ecx+60h] ; jmp 0x006B0210` (the reference passes through).
// CX1 (link-first group 1): moved off its pad forwarder stand-in onto the shared engine/CThingPhysical.h (the defines of the next row
//   0x006A4DD0 GetMapSizeZBelowAt; opt-in FABLE_RETAIL_CTHINGPHYSICAL_APPLYACCELERATION) and engine/CTCPhysicsBase.h.
//   Name: Ego_r.pdb 0x00683E10 + FableWin.pdb 0x01F20AD0; the retail run ValidateInitialisation 0x006A4D60, CanBlockNavigatingCreature
//   0x006A4D90, this row, GetMapSizeZBelowAt 0x006A4DD0 is the Ego_r run 0x00683DA0, 0x00683DE0, 0x00683E10, 0x00683E20. The callee
//   0x006B0210 is Ego_r.pdb / FableWin.pdb CTCPhysicsBase::ApplyAcceleration (same parameter).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CREATURE_NAV_FLEE_COVER_PASS30
#define FABLE_RETAIL_CTHINGPHYSICAL_APPLYACCELERATION
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_APPLYACCELERATION
#include "fable_string.h"
#include "engine/CThingPhysical.h"
#include "engine/CTCPhysicsBase.h"

void CThingPhysical::ApplyAcceleration(const C3DVector& acceleration)
{
    GetPhysicsTC()->ApplyAcceleration(acceleration);
}

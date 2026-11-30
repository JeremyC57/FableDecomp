// CThingFilter_IsWithinArea::operator()(CThing* thing) -- true when the thing lies within Radius (plus its own physics radius when IncludeThingRad) of the segment StartPos..EndPos in the XY plane
// Leaf: ??RCThingFilter_IsWithinArea@@QBE_NABVCThing@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007FD830, length 116 bytes.
// Callees: CThing::GetPos @ 0x004C73D0 (manifest "CVertexBufferWin32::DoSizeof" is a propagated label),
// NPhysicsHelpers::GetLineOutFromClosestPointOnFiniteLineToPoint(const C3DVector&, const C3DVector&, const C3DVector&) @ 0x008F5B50
// (__fastcall returning C3DVector through a hidden pointer in ecx, so C3DVector is non-POD here).
// Layout: PDB CThingFilter_IsWithinArea { C3DVector* StartPos (+0); C3DVector* EndPos (+4); float Radius (+8); bool IncludeThingRad (+0xc); };
// retail CThing PhysicsTC +0x60, the physics component's radius float at +0x34 (local model).
// Shape: the thing radius is a float local zeroed first and overwritten when IncludeThingRad; the line-out vector
// is a named local; `out.X*out.X + out.Y*out.Y < r*r` (VC7.1 emits the Y term first) with the compare materialised as an int.
#include "engine/C3DVector.h"
class CTCPhysicsBase { public:
    unsigned char _pad00[0x34];
    float         m_radius;                     // +0x34
};
#include "engine/CThing.h"
namespace NPhysicsHelpers {
C3DVector __fastcall GetLineOutFromClosestPointOnFiniteLineToPoint(const C3DVector& start, const C3DVector& end, const C3DVector& point);   // 0x008F5B50 (Ego_r / FableWin namespace function)
}
// NF533 (2026-11-30): the row-local filter class ported onto engine/CThingFilter_IsWithinArea.h under its opt-in
//   FABLE_RETAIL_EXPLOSION_HITS_PASS29 (Ego_r / FableWin ??RCThingFilter_IsWithinArea@@QBE_NABVCThing@@@Z; StartPos +0x00 and
//   EndPos +0x04 as const C3DVector&, Radius +0x08, IncludeThingRad +0x0c).
#define FABLE_RETAIL_EXPLOSION_HITS_PASS29
#include "engine/CThingFilter_IsWithinArea.h"

bool CThingFilter_IsWithinArea::operator()(const CThing& thing) const
{
    float thingRadius = 0.0f;
    if (IncludeThingRad)
        thingRadius = thing.GetPhysicsTC()->m_radius;
    C3DVector out = NPhysicsHelpers::GetLineOutFromClosestPointOnFiniteLineToPoint(StartPos, EndPos, thing.GetPos());
    float radius = thingRadius + Radius;
    return out.X * out.X + out.Y * out.Y < radius * radius;
}
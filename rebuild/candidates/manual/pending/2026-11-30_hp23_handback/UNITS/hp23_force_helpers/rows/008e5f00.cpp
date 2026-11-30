// CTCPhysicsStandard::ApplyGravitationalForces() -- gravity: apply a -0.12 Z acceleration unless the thing rests still on near-flat ground
// Leaf: ?ApplyGravitationalForces@CTCPhysicsStandard@@IAEXXZ
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Also: local GetLengthSquared respelled GetSquaredMagnitude (the header / FableWin.pdb method, same computation).
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E5F00, 168 bytes (plain `ret`). No call or data reference to this body was found
//   (xref.py); it is byte-identical to the gravity half of 0x008E5670.
// Identity (HP22 / HP23, F514-5; three sources): FableWin.pdb tc_physics_standard_movement.obj lists PerformForceUpdates 0x02AE2870,
//   ApplyGravitationalForces 0x02AE28A0, ApplyEnvironmentalForces 0x02AE2990 in that order, as retail has 0x008E5F00 then 0x008E5FB0
//   after Move 0x008E5D40; FableWin's gravitational body calls GetWorldMap, CWorldMap::GetGroundFaceNormalAt and ApplyAcceleration, as
//   this one does. FableWin.pdb ?ApplyGravitationalForces@CTCPhysicsStandard@@IAEXXZ (protected, non-virtual; one PDB: Ego_r.pdb has no
//   name for it). Was the mis-spelled public ?PerformForceUpdates@CTCPhysicsStandard@@QAEXXZ over a row-local CTCPhysicsBase model.
// Callees: virtual IsAffectedByGravity slot 48 (+0xc0), IsOnGroundSurface slot 56 (+0xe0); CTCPhysicsBase::GetWorldMap() @ 0x006AF620,
//   CWorldMap::GetGroundFaceNormalAt(const C3DVector&) const @ 0x0063AB10, CTCPhysicsBase::ApplyAcceleration @ 0x006B0210.
//   Floats: 0.98f @ 0x01287364, DELTA_NOTIONAL_ZERO @ 0x0129BA3C (1e-4f).
// Shape: as 0x008E5670 (one `||` chain, inline GetSquaredMagnitude() on the x87 stack). HP23 (2026-11-30): on the shared retail headers
//   (CTCPhysicsStandard / CTCPhysicsBase / CTCBase / CWorldMap retail branches; the new add-only FABLE_RETAIL_CTCPHYSICSSTANDARD_FORCE_HELPERS).
#define FABLE_RETAIL_CTCPHYSICSSTANDARD
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_FORCE_HELPERS
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_WORLDMAP
#define FABLE_RETAIL_CTCPHYSICSBASE_APPLYACCELERATION
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_GROUNDFACENORMAL
#include "engine/CThing.h"
#include "engine/C3DVector.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCPhysicsStandard.h"
#include "engine/CWorldMap.h"
extern const float DELTA_NOTIONAL_ZERO;           // 0x0129BA3C = 1e-4f

void CTCPhysicsStandard::ApplyGravitationalForces()
{
    if (IsAffectedByGravity()) {
        if (!IsOnGroundSurface() || GetWorldMap().GetGroundFaceNormalAt(Position).Z < 0.98f
            || Velocity.GetSquaredMagnitude() > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO)
            ApplyAcceleration(C3DVector(0.0f, 0.0f, -0.12f));
    }
}

// CTCPhysicsStandard::ApplyEnvironmentalForces() -- air resistance: when the thing is affected by air (slot 49), scale its velocity by (1 - air resistance)
// Leaf: ?ApplyEnvironmentalForces@CTCPhysicsStandard@@IAEXXZ
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E5FB0, 52 bytes. Callees: virtual IsAffectedByAir slot 49 (+0xc4) on `this`,
//   CTCPhysicsBase::GetAirResistance @ 0x006AFDE0 on `this`; the 1.0f constant @ 0x0122DED8. No xrefs; byte-identical to the air half
//   of 0x008E5670.
// Identity (HP22 / HP23, F514-5; three sources): FableWin.pdb tc_physics_standard_movement.obj lists PerformForceUpdates 0x02AE2870,
//   ApplyGravitationalForces 0x02AE28A0, ApplyEnvironmentalForces 0x02AE2990 in that order, as retail has 0x008E5F00 then 0x008E5FB0;
//   FableWin's PerformForceUpdates calls the environmental helper first, as retail 0x008E5670's air half comes first; FableWin's
//   environmental body calls GetAirResistance and C3DVector::operator*=(float), as this one does. FableWin.pdb
//   ?ApplyEnvironmentalForces@CTCPhysicsStandard@@IAEXXZ (protected, non-virtual; one PDB). Was the propagated catalog label
//   ?AddToRenderList@CThing@@QAEXXZ (0x004C7AC0 keeps that name) over a row-local CTCPhysicsBase model.
// Shape: `call ; fsubr [1.0]` is `1.0f - GetAirResistance()`; the factor stays on the x87 stack and each
// component is `fld st(0) ; fmul [m] ; fstp [m]`, the last one consuming it: an inline C3DVector `*=` float.
// HP23 (2026-11-30): on the shared retail headers (CTCPhysicsStandard / CTCPhysicsBase / CTCBase retail branches; the new add-only
//   FABLE_RETAIL_CTCPHYSICSSTANDARD_FORCE_HELPERS).
#define FABLE_RETAIL_CTCPHYSICSSTANDARD
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_FORCE_HELPERS
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_GETAIRRESISTANCE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CThing.h"
#include "engine/C3DVector.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCPhysicsStandard.h"

void CTCPhysicsStandard::ApplyEnvironmentalForces()
{
    if (IsAffectedByAir())
        Velocity *= 1.0f - GetAirResistance();
}

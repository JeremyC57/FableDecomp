// CExplosiveTrailDef::Transfer(CPersistContext& context) -- persist the trap definition index and the eight trail tuning floats, then clamp FractionOfLifetimeToTurnTowardsTarget into [0, 1]
// Leaf: ?Transfer@CExplosiveTrailDef@@UAEXAAVCPersistContext@@@Z
// Name: slot 18 of the class table 0x01232B54; Ego_r.pdb 0x00458723, FableWin.pdb 0x0194FBDE.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453178, 152 bytes.
// Callees: the persist context's typed transfer helpers @ 0x00431102 (CPersistContext::Transfer<long>, the def index) and @ 0x00431061 (CPersistContext::Transfer<float>, each float).
//   Float pool: 0x0122DEDC = 0.0f, 0x0122DED8 = 1.0f.
// Layout: engine/CExplosiveTrailDef.h (TrapDefIndex +0x28 .. SecondsIcicleAttackTargetPositionPredictionTime +0x48).
// Shape: each member goes by address in declaration order; FractionOfLifetimeToTurnTowardsTarget's address is kept in
//   ebx for the clamp and the last member's address is formed in place (`add esi,48h`); the clamp is
//   `if (f < 0) f = 0; else if (f > 1) f = 1;` -- fldz / fld1 meet in one shared `fstp`, and the in-range path stores nothing
//   (`test ah,5 ; jp` is the `< 0` test, `test ah,41h ; jne` the `> 1` test).
// Pragma: `#pragma optimize("s", on)` -- a size TU: every member address goes through eax, and the clamp constants are
//   fldz / fld1 into one shared fstp (the speed build stores integer immediates).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CEXPLOSIVETRAILDEF_ALLOC
#define FABLE_RETAIL_CEXPLOSIVETRAILDEF_DEF_VIRTUALS
#define FABLE_RETAIL_EXPLOSIVE_TRAIL_UPDATE_PASS28
#include "fable_string.h"
#include "engine/CExplosiveTrailDef.h"
#pragma optimize("s", on)

class CPersistContext { public:
    template <class T> void Transfer(T& value);
};

void CExplosiveTrailDef::Transfer(CPersistContext& context)
{
    context.Transfer(TrapDefIndex);
    context.Transfer(SecondsBetweenTraps);
    context.Transfer(DistanceBetweenTraps);
    context.Transfer(SecondsForTrapPersistance);
    context.Transfer(SecondsTrailLifetime);
    context.Transfer(DistanceForLateralDeviation);
    context.Transfer(DegreesMaxTurnTowardsTargetPerTrap);
    context.Transfer(FractionOfLifetimeToTurnTowardsTarget);
    context.Transfer(SecondsIcicleAttackTargetPositionPredictionTime);
    if (FractionOfLifetimeToTurnTowardsTarget < 0.0f)
        FractionOfLifetimeToTurnTowardsTarget = 0.0f;
    else if (FractionOfLifetimeToTurnTowardsTarget > 1.0f)
        FractionOfLifetimeToTurnTowardsTarget = 1.0f;
}

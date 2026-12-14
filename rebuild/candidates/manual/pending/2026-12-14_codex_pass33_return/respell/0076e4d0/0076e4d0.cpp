// 0076e4d0 CTCWeaponTrail::GetLastWeaponTrailPoints
// Leaf: ?GetLastWeaponTrailPoints@CTCWeaponTrail@@ABE_NAAV?$vector@U?$pair@VC3DVector@@V1@@std@@V?$allocator@U?$pair@VC3DVector@@V1@@std@@@2@@std@@ABV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@3@@Z
// Descriptive: one-source:caller. 007700d0 The frozen private collector at 0076e4d0 calls the protected growth operation on the point pair vector.
// Descriptive: one-source:caller. 0076f780 The 007700d0 head and tail copies pass mutable point pair ranges. The const range copy is separate at 0076f8e0.
// Descriptive: one-source:caller. 0076f7d0 The 007700d0 repeated-value path passes a point pair reference and unsigned count to the fastcall STLport fill.
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_ADVANCE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#include "engine/CTCWeaponTrail.h"
extern long g_WeaponTrailInterpolationSteps; // 013828a0
typedef CEnginePrimitiveWeaponTrail::CWeaponTrailEntry CWeaponTrailEntry;

bool CTCWeaponTrail::GetLastWeaponTrailPoints(std::vector<std::pair<C3DVector, C3DVector> >& points,
                                              const std::list<CWeaponTrailEntry>& trail) const
{
    long count = trail.size();
    if (count > 1) {
        long steps = g_WeaponTrailInterpolationSteps + 1;
        long n = count < steps ? count : steps;
        std::list<CWeaponTrailEntry>::const_iterator it = trail.end();
        std::advance(it, -n);
        for (; it != trail.end(); ++it)
            points.push_back(std::pair<C3DVector, C3DVector>(it->Top, it->Bottom));
        return true;
    }
    return false;
}

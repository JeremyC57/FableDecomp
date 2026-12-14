// Leaf: ?ProcessWeaponTrailPointsToIncludeCylinderCloseToCreatureAxis@?A0xb3bb2fef@@YIXAAV?$vector@U?$pair@VC3DVector@@V1@@std@@V?$allocator@U?$pair@VC3DVector@@V1@@std@@@2@@std@@ABVCThing@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_SQUAREDMAGNITUDE_ZYX
#define FABLE_RETAIL_C3DVECTOR_SQUARED2D_ONE_EXPRESSION_PASS23
#define FABLE_RETAIL_C3DVECTOR_DOT_ORIGINAL_SCOPE_PASS23
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "stlport/fable_containers.h"
#include "fable_assert.h"
#define FABLE_RETAIL_COMBAT_WEAPON_TRAIL_EXTENSION_PASS32
#include "engine/NGlobalConsole.h"
typedef std::pair<C3DVector,C3DVector> TrailPoint;
typedef std::vector<TrailPoint> TrailList;
namespace {
void __fastcall ProcessWeaponTrailPointsToIncludeCylinderCloseToCreatureAxis(TrailList& trail_list, const CThing& thing)
{
    if (!NGlobalConsole::GEnableCombatWeaponTrailExtension)
        return;
    const C3DVector& pos_to_get_near = thing.GetPos();
    for (TrailList::iterator it = trail_list.begin(); it != trail_list.end(); ++it) {
        TrailPoint& posns = *it;
        C3DVector line = posns.second - posns.first;
        C3DVector offset = posns.first - pos_to_get_near;
        float mag_sqr = line.GetSquaredMagnitude2D();
        if (mag_sqr > DELTA_NOTIONAL_ZERO) {
            float lambda_param_2d = (C3DVector(offset.X, offset.Y, 0).Dot(C3DVector(line.X, line.Y, 0)) * -1.0f) / mag_sqr;
            C3DVector closest_approach_2d = posns.first + line * lambda_param_2d;
            float lambda_param_3d;
            if (fabs(line.X) > fabs(line.Y))
                lambda_param_3d = (closest_approach_2d.X - posns.first.X) / line.X;
            else
                lambda_param_3d = (closest_approach_2d.Y - posns.first.Y) / line.Y;
            C3DVector closest_approach_3d = posns.first + line * lambda_param_3d;
            if ((pos_to_get_near - posns.first).GetSquaredMagnitude2D() < (pos_to_get_near - posns.second).GetSquaredMagnitude2D()) {
                if ((closest_approach_3d - posns.second).GetSquaredMagnitude() > (posns.first - posns.second).GetSquaredMagnitude())
                    posns.first = closest_approach_3d;
            } else {
                if ((closest_approach_3d - posns.first).GetSquaredMagnitude() > (posns.second - posns.first).GetSquaredMagnitude()) {
                    posns.second = closest_approach_3d;
                    FABLE_RETAIL_ASSERT(line.GetSquaredMagnitude() - (posns.second - posns.first).GetSquaredMagnitude() < DELTA_NOTIONAL_ZERO);
                }
            }
        }
    }
}
}

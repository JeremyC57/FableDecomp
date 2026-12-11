// 00a18fc0 CNavigatorFlyer::MoveToPosProximity -- Validates the destination and computes the next above-ground flight step.
// Flags: /d2inlT114
// Inline-budget: inline C3DVector::operator!= as at 00A18FDF. T95 leaves a call, T114 expands all three epsilon comparisons.
// Retail: 0x00A18FC0, 1125 bytes, thiscall.
// Leaf: ?MoveToPosProximity@CNavigatorFlyer@@UAE?AW4ENavigatorReturn@@ABVC3DVector@@0MMAAV3@_N22222M@Z
#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_CNAVIGATORBASE_HEIGHTTHEMES
#define FABLE_RETAIL_CNAVIGATORFLYER
#define FABLE_RETAIL_CNAVIGATORMANAGER
#define FABLE_RETAIL_CNAVIGATORMANAGER_SAMEMAP
#define FABLE_RETAIL_CNAVIGATORMANAGER_GETNODEAT
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_FLYER_THEME_HEIGHT_PASS32
#define FABLE_RETAIL_CNAVIGATORBASE_RADIUS
#define FABLE_RETAIL_C3DVECTOR_NOT_EQUAL
#define FABLE_RETAIL_C2DVECTOR_GFGET2DDISTANCESQUARED
#define FABLE_RETAIL_C2DVECTOR_ORIGINAL_DISTANCE_PASS26
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C3DVECTOR_SQUARED_MAGNITUDE_ORIGINAL_EXPR_PASS23
#include "engine/ENavigatorReturn.h"
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CNavigatorFlyer.h"
#include "engine/CNavigatorManager.h"
#include <math.h>
extern const float DELTA_NOTIONAL_ZERO;
namespace { extern C3DVector ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM; }
// Ego_d lib_navigator_flyer.cpp S_LDATA32, corroborated by the native altitude clamp at 0x0129CB48.
extern const float MIN_HEIGHT_TO_KEEP_ABOVE_GROUND_IN_FLIGHT;

ENavigatorReturn CNavigatorFlyer::MoveToPosProximity(
    const C3DVector& current_pos, const C3DVector& dest_pos, float proximity,
    float current_speed, C3DVector& resulting_vector, bool avoid_dynamic_obstacles,
    bool avoid_static_obstacles, bool reduce_speed_when_near, bool fail_on_dynamic_blockage,
    bool high_priority, bool ignore_path_preferability, float distance_to_lod_centre)
{
    if (Interrupted || !OnRoute || dest_pos != DestinationPos) {
        Interrupted = false;
        DestinationPos = dest_pos;
        if (!NavigationManager->GetNodeAt(dest_pos, false) ||
            dest_pos.Z < GetThemeHeightAt(dest_pos) - DELTA_NOTIONAL_ZERO ||
            !NavigationManager->IsInSameMap(current_pos, dest_pos)) {
            OnRoute = false;
            return NAV_CANNOT_REACH_TARGET;
        }
        OnRoute = true;
    }
    float prox_and_rad_sq = GFSqr(proximity + PeekNavigatorRadius());
    C3DVector straight_path = dest_pos - current_pos;
    if (straight_path.GetSquaredMagnitude() <= prox_and_rad_sq) {
        resulting_vector.Initialise(0.0f, 0.0f, 0.0f);
        OnRoute = false;
        return NAV_REACHED_TARGET;
    }
    if (straight_path.GetSquaredMagnitude2D() <= prox_and_rad_sq &&
        dest_pos.Z > GetThemeHeightAt(dest_pos) + DELTA_NOTIONAL_ZERO) {
        resulting_vector.Initialise(0.0f, 0.0f, 0.0f);
        OnRoute = false;
        return NAV_REACHED_TARGET;
    }
    float speed_sq = GFSqr(current_speed);
    if (straight_path.GetSquaredMagnitude() > speed_sq) {
        straight_path.Normalise();
        straight_path *= current_speed;
    }
    C3DVector new_pos = current_pos + straight_path;
    float ground_height = FindPosZAtIncludingThemes(new_pos + ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM, true);
    if (GFGet2DDistanceSquared(current_pos, dest_pos) > GFSqr(current_speed)) {
        if (new_pos.Z - ground_height < MIN_HEIGHT_TO_KEEP_ABOVE_GROUND_IN_FLIGHT) {
            new_pos.Z = MIN_HEIGHT_TO_KEEP_ABOVE_GROUND_IN_FLIGHT + ground_height;
            straight_path = new_pos - current_pos;
            straight_path.Normalise();
            straight_path *= current_speed;
        }
    }
    if (new_pos.Z < ground_height) {
        new_pos.Z = ground_height + MIN_HEIGHT_TO_KEEP_ABOVE_GROUND_IN_FLIGHT;
        straight_path = new_pos - current_pos;
    }
    resulting_vector = straight_path;
    return NAV_MOVING_TO_TARGET;
}

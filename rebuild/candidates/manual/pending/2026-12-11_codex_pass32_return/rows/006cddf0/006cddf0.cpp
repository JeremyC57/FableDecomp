#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_C3DVECTOR_SQUARED2D_ONE_EXPRESSION_PASS23
// Leaf: ?IsMovementBlockedAt@CGroundNavigatorExternalInterface@@UBE_NABVC3DVector@@0AA_N1@Z
#define FABLE_RETAIL_GROUND_AVOIDANCE_PASS32
#define FABLE_RETAIL_HERO_APPEARANCE_UPDATE_PASS30
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL
#define FABLE_RETAIL_GROUP_ACTION_NAVIGATION
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NAVIGABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS_FIRST
#define FABLE_RETAIL_THING_TYPE_IDS
#include <math.h>
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingManager.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_IsNot.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/CGroundNavigatorExternalInterface.h"
#include "engine/GFLimit.h"


extern const float DELTA_NOTIONAL_ZERO;
float FABLE_FASTCALL GFGetShortestDistance2DSquaredBetweenPointAndLine(
    const C2DVector&, const C2DVector&, const C2DVector&, float&);


namespace std {
template<> vector<const CThingCreatureBase*>::vector(const allocator<const CThingCreatureBase*>&);
template<> vector<const CThingCreatureBase*>::~vector();
template<> void vector<const CThingCreatureBase*>::reserve(size_type);
}

bool CGroundNavigatorExternalInterface::IsMovementBlockedAt(const C3DVector& pos,
    const C3DVector& movement, bool& turn_clockwise, bool& stop_movement) const
{
    stop_movement = false;
    long box_width_and_height = long(Creature->GetPhysicsTC()->GetRadius() * 2);
    float vec_mag = movement.GetMagnitude2D();
    if (vec_mag <= DELTA_NOTIONAL_ZERO)
        return false;

    C3DVector norm_movement = movement;
    norm_movement.Normalise();
    GFLimitLower(box_width_and_height, std::max(long(vec_mag), 2L));
    C2DBoxI area(pos.ToC2DCoordI(), box_width_and_height);
    const CThingSearchTools& search_tools = Creature->PeekThingSearchTools();
    std::vector<const CThingCreatureBase*> creature_list;
    creature_list.reserve(8);
    search_tools.GetAllThingsInRoughArea<CThingCreatureBase>(area, CThingFilter_IsNot(*Creature), creature_list);

    const CTCCreatureNavigation* nav;
    Creature->PeekTC(&nav);
    bool found_one_too_close = false;
    float dist_apart_sq = -1.0f;
    for (std::vector<const CThingCreatureBase*>::const_iterator it = creature_list.begin(); it != creature_list.end(); ++it) {
        const CThingCreatureBase* pcreature = *it;
        if (pcreature == nav->GetPThingToNotAvoid())
            continue;
        if (fabs(pcreature->PeekPos().Z - pos.Z) >= 1.5f)
            continue;

        float radii_vec_mag = (vec_mag + (pcreature->GetPhysicsTC()->GetRadius() + Creature->GetPhysicsTC()->GetRadius()) * 2) + 2.0f;
        C3DVector mov_with_radii_vec = norm_movement * radii_vec_mag;
        float radii_sq = GFSqr(Creature->GetPhysicsTC()->GetRadius() + pcreature->GetPhysicsTC()->GetRadius() + 0.2f);
        float dist_along_line;
        float dist_from_line_sq = GFGetShortestDistance2DSquaredBetweenPointAndLine(
            pos, pos + mov_with_radii_vec, pcreature->PeekPos(), dist_along_line);
        const C3DVector separation = (Creature->PeekPos() + movement) - pcreature->PeekPos();
        float this_thing_dist_apart_sq = separation.GetSquaredMagnitude2D();
        if (pcreature->GetType() == THING_TYPE_PLAYER_CREATURE && this_thing_dist_apart_sq <= radii_sq) {
            stop_movement = true;
            return true;
        }
        if (dist_along_line > 0 && dist_along_line <= 1 && dist_from_line_sq <= radii_sq * 4 &&
                (!found_one_too_close || this_thing_dist_apart_sq < dist_apart_sq)) {
            found_one_too_close = true;
            dist_apart_sq = this_thing_dist_apart_sq;
            C2DVector to_creature(pcreature->PeekPos() - pos);
            C2DVector normal(movement.Y, -movement.X);
            float dot_product = to_creature.Dot(normal);
            if (dot_product <= 0)
                turn_clockwise = true;
            else
                turn_clockwise = false;
        }
    }
    return found_one_too_close;
}

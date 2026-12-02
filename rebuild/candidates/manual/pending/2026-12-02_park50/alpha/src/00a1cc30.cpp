// CNavigatorAStar::ConstructFinalRoute -- rebuild waypoints from the A* parent chain.
// Leaf: ?ConstructFinalRoute@CNavigatorAStar@@AAEXPBVCAStarState@1@@Z
// Flags:
#define FABLE_RETAIL_CNAVIGATORASTAR_INTERSECTIONS_PASS23
#define FABLE_RETAIL_CANAVQUADTREENODE_GETSIZE_OUTOFLINE
#define FABLE_RETAIL_CNAVIGATORBASE_RADIUS
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_NAV_NODETYPE_ORIGINAL_POLYMORPHISM_PASS23
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REMOVE_IF_OUTOFLINE
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_CNAVIGATORBASE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CNAVIGATORMANAGER
#define FABLE_RETAIL_CNAVIGATORMANAGER_QUEUE_PASS23
#define FABLE_RETAIL_CPRIORITYQUEUE_API_PASS23
#define FABLE_RETAIL_CNAVIGATORASTAR_SEARCH_PASS23
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_CENTRE
#include "engine/C3DVector.h"
#include "engine/C2DBoxF.h"
#include "engine/CNavigatorExternalInterface.h"
#include "engine/CNavigatorAStar.h"

#ifdef _MSC_VER
#pragma intrinsic(fabs)
#endif
std::pair<C2DVector, C2DVector> CNavigatorAStar::GetIntersectionPointsBetweenNodes(const CANavQuadTreeNode& from, const CANavQuadTreeNode& to, float distance) const
{
    C2DBoxF fromBox(from.GetPosition(), from.GetSize() * 0.5f);
    C2DBoxF toBox(to.GetPosition(), to.GetSize() * 0.5f);
    if ((float)fabs(fromBox.BRX - toBox.TLX) < DELTA_NOTIONAL_ZERO) {
        if ((float)fabs(from.GetPosition().Y - to.GetPosition().Y) < DELTA_NOTIONAL_ZERO) {
            C2DVector first(fromBox.BRX - distance, from.GetPosition().Y);
            C2DVector second(fromBox.BRX + distance, from.GetPosition().Y);
            return std::pair<C2DVector, C2DVector>(first, second);
        } else {
            float gradient = (to.GetPosition().Y - from.GetPosition().Y) / (to.GetPosition().X - from.GetPosition().X);
            float offset1 = from.GetSize() * 0.5f - distance;
            C2DVector first(fromBox.BRX - distance, offset1 * gradient + from.GetPosition().Y);
            float offset2 = from.GetSize() * 0.5f + distance;
            C2DVector second(fromBox.BRX + distance, offset2 * gradient + from.GetPosition().Y);
            return std::pair<C2DVector, C2DVector>(first, second);
        }
    } else if ((float)fabs(fromBox.TLX - toBox.BRX) < DELTA_NOTIONAL_ZERO) {
        if ((float)fabs(from.GetPosition().Y - to.GetPosition().Y) < DELTA_NOTIONAL_ZERO) {
            C2DVector first(fromBox.TLX + distance, from.GetPosition().Y);
            C2DVector second(fromBox.TLX - distance, from.GetPosition().Y);
            return std::pair<C2DVector, C2DVector>(first, second);
        } else {
            float gradient = (to.GetPosition().Y - from.GetPosition().Y) / (to.GetPosition().X - from.GetPosition().X);
            float offset1 = distance - from.GetSize() * 0.5f;
            C2DVector first(fromBox.TLX + distance, offset1 * gradient + from.GetPosition().Y);
            float offset2 = -(from.GetSize() * 0.5f) - distance;
            C2DVector second(fromBox.TLX - distance, offset2 * gradient + from.GetPosition().Y);
            return std::pair<C2DVector, C2DVector>(first, second);
        }
    } else if ((float)fabs(fromBox.BRY - toBox.TLY) < DELTA_NOTIONAL_ZERO) {
        if ((float)fabs(from.GetPosition().X - to.GetPosition().X) < DELTA_NOTIONAL_ZERO) {
            C2DVector first(from.GetPosition().X, fromBox.BRY - distance);
            C2DVector second(from.GetPosition().X, fromBox.BRY + distance);
            return std::pair<C2DVector, C2DVector>(first, second);
        } else {
            float gradient = (to.GetPosition().X - from.GetPosition().X) / (to.GetPosition().Y - from.GetPosition().Y);
            float offset1 = from.GetSize() * 0.5f - distance;
            C2DVector first(offset1 * gradient + from.GetPosition().X, fromBox.BRY - distance);
            float offset2 = from.GetSize() * 0.5f + distance;
            C2DVector second(offset2 * gradient + from.GetPosition().X, fromBox.BRY + distance);
            return std::pair<C2DVector, C2DVector>(first, second);
        }
    } else {
        if ((float)fabs(from.GetPosition().X - to.GetPosition().X) < DELTA_NOTIONAL_ZERO) {
            C2DVector first(from.GetPosition().X, fromBox.TLY + distance);
            C2DVector second(from.GetPosition().X, fromBox.TLY - distance);
            return std::pair<C2DVector, C2DVector>(first, second);
        } else {
            float gradient = (to.GetPosition().X - from.GetPosition().X) / (to.GetPosition().Y - from.GetPosition().Y);
            float offset1 = distance - from.GetSize() * 0.5f;
            C2DVector first(offset1 * gradient + from.GetPosition().X, fromBox.TLY + distance);
            float offset2 = -(from.GetSize() * 0.5f) - distance;
            C2DVector second(offset2 * gradient + from.GetPosition().X, fromBox.TLY - distance);
            return std::pair<C2DVector, C2DVector>(first, second);
        }
    }
}

extern long NumberOfPeopleCalculatingRoute;
extern long NumberOfPeopleCalculatingRouteDuringMaximumNumberOfStates;

void CNavigatorAStar::ConstructFinalRoute(const CAStarState* goal_state)
{
    const float navigator_radius = (PInterface->PeekNavigatorRadius(false));
    if (CAStarState::NumberOfAStarStates > CAStarState::MaximumNumberOfStates) {
        CAStarState::MaximumNumberOfStates = CAStarState::NumberOfAStarStates;
        CAStarState::NumberOfClosedStatesDuringMaximumNumberOfStates = CAStarState::NumberOfClosedStates;
        CAStarState::NumberOfOpenStatesDuringMaximumNumberOfStates = CAStarState::NumberOfOpenStates;
        NumberOfPeopleCalculatingRouteDuringMaximumNumberOfStates = NumberOfPeopleCalculatingRoute;
    }
    Route.clear();
    Route.push_front(CNavWayPoint(goal_state->GetPosition(), (unsigned char)goal_state->GetNode()->GetNavLayer(), true));
    const CAStarState* previous_state = goal_state;
    for (const CAStarState* next_state = goal_state->GetParentState(); next_state; next_state = next_state->GetParentState()) {
        if (previous_state->GetNode()->GetNavLayer() == next_state->GetNode()->GetNavLayer()) {
            std::pair<C2DVector,C2DVector> intersection_points = GetIntersectionPointsBetweenNodes(
                *previous_state->GetNode(), *next_state->GetNode(), navigator_radius);
            if (previous_state->GetNode()->GetSize() > navigator_radius + navigator_radius)
                Route.push_front(CNavWayPoint(intersection_points.first, (unsigned char)previous_state->GetNode()->GetNavLayer(), true));
            if (next_state->GetNode()->GetSize() > navigator_radius + navigator_radius)
                Route.push_front(CNavWayPoint(intersection_points.second, (unsigned char)next_state->GetNode()->GetNavLayer(), true));
        }
        Route.push_front(CNavWayPoint(next_state->GetPosition(), (unsigned char)next_state->GetNode()->GetNavLayer(), true));
        previous_state = next_state;
    }
    States.clear();
    OpenList.Clear();
    --NumberOfPeopleCalculatingRoute;
    NavigationManager.GetNavigatorQueueManager().RemoveNavigatorFromQueue(*this);
}

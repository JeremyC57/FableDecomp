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
#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_CNAVIGATORBASE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CNAVIGATORMANAGER
#define FABLE_RETAIL_CNAVIGATORQUEUEMANAGER_REMOVE_DECL
#define FABLE_RETAIL_CNAVIGATORMANAGER_QUEUE_PASS23
#define FABLE_RETAIL_CPRIORITYQUEUE_API_PASS23
#define FABLE_RETAIL_CNAVIGATORASTAR_SEARCH_PASS23
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_CENTRE
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ASTAR_PUSHHEAP_PASS23
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_CANAVQUADTREENODE_ISNAVIGABLE
#define FABLE_RETAIL_CPRIORITYQUEUE_POP_HELPER_PASS23
#define FABLE_RETAIL_CPRIORITYQUEUE_PUSH_RANGE_PASS23
#define FABLE_RETAIL_CPRIORITYQUEUE_ELEMENT_FIRST_PASS23
#define FABLE_RETAIL_CPRIORITYQUEUE_PUSH_CALL_PASS23
#define FABLE_RETAIL_STLP_TREE_ASTAR_FIND_CALL_PASS23
#define FABLE_RETAIL_CNAVIGATORASTAR_LOOKUP_REFERENCE_PASS23
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_CSMALLVECTOR_ITERATORS_PASS23
#define FABLE_RETAIL_CNAVIGATORASTAR_PRECALC_ROUTE
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_C2DVECTOR_ASSIGN3D
#define FABLE_RETAIL_CNAVIGATORBASE_LEVEL_PASS27
#define FABLE_RETAIL_CNAVIGATORMANAGER_GETNODEAT
#define FABLE_RETAIL_NAV_RANDOM_POS_PASS30
#define FABLE_RETAIL_CNAVIGATORBASE_HEIGHTTHEMES
#include "engine/C3DVector.h"
#include "engine/C2DBoxF.h"
#include "engine/CNavigatorExternalInterface.h"
#include "engine/CNavigatorAStar.h"

#include "engine/CNavNavigableLeafNode.h"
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

// Both original lib_navigator_a_star objects report S_LDATA32 and the same unnamed namespace.
namespace {
long CallsLeftBeforeDisplayingCounters = 50;
long NumberOfPeopleCalculatingRoute;
long NumberOfPeopleCalculatingRouteDuringMaximumNumberOfStates;
}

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

void CNavigatorAStar::Initialise(const CANavQuadTreeNode* start_node, const CANavQuadTreeNode* goal_node, const C2DVector& start_pos,
                                 const C2DVector& goal_pos, const CANavQuadTreeNode* requested_node, const C3DVector& requested_pos,
                                 bool avoid_static_obstacles, bool high_priority, float distance_to_lod_centre)
{
    if (States.size() != 0)
        --NumberOfPeopleCalculatingRoute;
    NavigationManager.GetNavigatorQueueManager().RemoveNavigatorFromQueue(*this);
    States.clear();
    Route.clear();
    OpenList.Clear();
    CullFront = Route.begin();
    CullBack = Route.end();
    if (avoid_static_obstacles && !IsEqual(start_node, goal_node)) {
        CAStarState start_state(start_node, 0);
        start_state.SetOnOpen();
        start_state.SetCostToThisState(0.0f);
        // Fidelity: retain scalar call-result parentheses for the native fstp/counter schedule.
        start_state.SetTotalCost((GetHeuristicCost(start_node, goal_node)));
        std::pair<std::map<long, CAStarState>::iterator, bool> state_it = States.insert(std::make_pair((long)start_node, start_state));
        OpenList.Push(&state_it.first->second, CAStarStateTotalGreaterThan());
        GotRoute = false;
        Culled = false;
        PartWayThroughAStar = true;
        ++NumberOfPeopleCalculatingRoute;
        NavigationManager.GetNavigatorQueueManager().AddNavigatorToQueue(*this, high_priority, distance_to_lod_centre);
    } else {
        GotRoute = true;
        Culled = true;
        PartWayThroughAStar = false;
        Route.push_front(CNavWayPoint(start_pos,(unsigned char)start_node->GetNavLayer(),true));
        Route.push_back(CNavWayPoint(goal_pos,(unsigned char)goal_node->GetNavLayer(),true));
        SteeringAgent->SetGoal(Route.back().Position, Route.size() > 1 ? (*++Route.begin()).Position : Route.front().Position);
    }
    StringLeadPosition = start_pos;
    SlowedDownForLastPoint = true;
    LastWayPointVisited = start_pos;
    GoalNode = goal_node;
    GoalPosition = goal_pos;
    if (requested_node->GetNodeType() != NAV_QUAD_TREE_BLOCKED_NODE)
        NodeAskedToGetTo = requested_node;
    else {
        BlockedNodeAskedToGetTo = *(const CNavBlockedQuadTreeNode*)requested_node;
        NodeAskedToGetTo = &BlockedNodeAskedToGetTo;
    }
    PosAskedToGetTo = requested_pos;
    Initialised = true;
    OnRoute = true;
    Interrupted = false;
    NoOfClockwiseTurns = 0;
    NoOfAntiClockwiseTurns = 0;
}
float CNavigatorAStar::GetCostFromNodeToNode(const CANavQuadTreeNode* from,const CANavQuadTreeNode* to,bool ignore_path_preferability) const
{
 float distance=GFGet2DDistance(from->GetPosition(),to->GetPosition());
 float factor=1.0f;
 if(!ignore_path_preferability){switch(to->GetPreferabilityCost()){
 case 0:factor=PInterface->GetMinPathCost();break;
 case 64:factor=(PInterface->GetMaxPathCost()+PInterface->GetMinPathCost())*0.5f;break;
 case 128:factor=PInterface->GetMaxPathCost();break;
 default:factor=PInterface->GetMaxPathCost();break;
 }}
 return factor*distance;
}

bool CNavigatorAStar::CalculateRoute(bool ignore_path_preferability)
{
 if(CAStarState::NumberOfAStarStates>CAStarState::MaximumNumberOfStates){
  CAStarState::MaximumNumberOfStates=CAStarState::NumberOfAStarStates;
  CAStarState::NumberOfClosedStatesDuringMaximumNumberOfStates=CAStarState::NumberOfClosedStates;
  CAStarState::NumberOfOpenStatesDuringMaximumNumberOfStates=CAStarState::NumberOfOpenStates;
  NumberOfPeopleCalculatingRouteDuringMaximumNumberOfStates=NumberOfPeopleCalculatingRoute;
 }
 if(--CallsLeftBeforeDisplayingCounters<=0)CallsLeftBeforeDisplayingCounters=50;
 if(!NavigationManager.GetNavigatorQueueManager().IsNavigatorAllowedToCalculateRoute(*this)){
  PartWayThroughAStar=true;return false;
 }
 while(!OpenList.IsEmpty()){
  CAStarState* best_state=OpenList.Pop(CAStarStateTotalGreaterThan());
  if(IsEqual(best_state->GetNode(),GoalNode)){
   ConstructFinalRoute(best_state);GotRoute=true;return true;
  }
  const CSmallVector<const CANavQuadTreeNode*,8>& neighbours=*best_state->GetNode()->GetNeighbours();
  for(CSmallVector<const CANavQuadTreeNode*,8>::const_iterator it=neighbours.begin();it!=neighbours.end();++it){
   --NavigationManager.NumberOfNodeExaminationsLeftThisFrame;
   const CANavQuadTreeNode* current_node=*it;
   if(!current_node->IsNavigable())continue;
   CAStarState* existing_state=GetStateFromOpenOrClosedList(current_node);
   if(existing_state){
    if(best_state->GetParentState()==existing_state||existing_state->IsOnClosed())continue;
    float new_cost=GetCostFromNodeToNode(best_state->GetNode(),existing_state->GetNode(),ignore_path_preferability);
    new_cost+=best_state->GetCostToState();
    if(new_cost<existing_state->GetCostToState()){
     existing_state->SetCostToThisState(new_cost);
     existing_state->SetTotalCost((GetHeuristicCost(existing_state->GetNode(),GoalNode))+new_cost);
     existing_state->SetParentState(best_state);
     OpenList.UpdateElement(existing_state,CAStarStateTotalGreaterThan());
    }
   }else{
    CAStarState new_state(current_node,best_state);
    float edge_cost=GetCostFromNodeToNode(best_state->GetNode(),current_node,ignore_path_preferability);
    new_state.SetCostToThisState(edge_cost+best_state->GetCostToState());
    float heuristic=GetHeuristicCost(current_node,GoalNode);
    new_state.SetTotalCost(heuristic+new_state.GetCostToState());
    new_state.SetOnOpen();
    std::pair<std::map<long,CAStarState>::iterator,bool> state_it=States.insert(std::make_pair((long)current_node,new_state));
    CAStarState* inserted_state=&state_it.first->second;
    OpenList.Push(inserted_state,CAStarStateTotalGreaterThan());
   }
  }
  best_state->SetOnClosed();
  if(NavigationManager.NumberOfNodeExaminationsLeftThisFrame<=0){PartWayThroughAStar=true;return false;}
 }
 return false;
}

void CNavigatorAStar::InitialiseFromPreCalculatedRoute(const C3DVector& from, const std::vector<std::pair<C2DVector,unsigned char> >& route, const C3DVector& to)
{
    if (States.size() != 0)
        --NumberOfPeopleCalculatingRoute;
    NavigationManager.GetNavigatorQueueManager().RemoveNavigatorFromQueue(*this);
    States.clear();
    Route.clear();
    OpenList.Clear();
    GotRoute = true;
    Culled = true;
    PartWayThroughAStar = false;
    for (unsigned long i=0; i<route.size(); ++i)
        Route.push_back(CNavWayPoint(route[i].first, route[i].second, true));
    CalculateNavigableWidthOfLine(from);
    SteeringAgent->SetGoal(Route.front().Position, Route.size() > 1 ? (*++Route.begin()).Position : Route.front().Position);
    StringLeadPosition = route[0].first;
    SlowedDownForLastPoint = true;
    LastWayPointVisited = route[0].first;
    GoalNode = GetNodeAt(to);
    GoalPosition = to;
    NodeAskedToGetTo = GoalNode;
    PosAskedToGetTo = to;
    Initialised = true;
    OnRoute = true;
    Interrupted = false;
    NoOfClockwiseTurns = 0;
    NoOfAntiClockwiseTurns = 0;
}
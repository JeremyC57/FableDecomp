// Actual shared classes and target body; test doubles replace only external operations.
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#ifndef _MSC_VER
#define __fastcall
#define __cdecl
#define __stdcall
#define __int64 long long
#define __declspec(x)
#define FABLE_PORTABLE
#endif
#define FABLE_RETAIL_PASS23_HOST_TEST_ABI
#define FABLE_RETAIL_STLP_HOST_TAGS_PASS23
#define FABLE_RETAIL_CNAVIGATORASTAR_CTOR_PASS23
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_CSMALLVECTOR_ITERATORS_PASS23
#define private public
#define protected public
static float MinCost,MaxCost,Radius;
static int RadiusCalls;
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

#undef private
#undef protected
static const CNavigatorExternalInterface* ActiveInterface;static int MinCalls,MaxCalls;
long NumberOfPeopleCalculatingRoute=0;
long CNavigatorAStar::CAStarState::NumberOfAStarStates=0;
long CNavigatorAStar::CAStarState::NumberOfClosedStates=0;
long CNavigatorAStar::CAStarState::NumberOfOpenStates=0;
long CNavigatorAStar::CAStarState::MaximumNumberOfStates=0;
long CNavigatorAStar::CAStarState::NumberOfClosedStatesDuringMaximumNumberOfStates=0;
long CNavigatorAStar::CAStarState::NumberOfOpenStatesDuringMaximumNumberOfStates=0;
namespace std {
template<class T,class A>template<class F>void list<T,A>::remove_if(F predicate){iterator i=begin();while(i!=end()){iterator current=i++;if(predicate(*current))erase(current);}}
template<class D>void _Rb_global<D>::_Rebalance(_Rb_tree_node_base* node,_Rb_tree_node_base*&root){assert(root&&node&&!node->_M_left&&!node->_M_right);root->_M_color=true;node->_M_color=true;}
}
class FixtureInterface:public CNavigatorExternalInterface{public:
bool IsMovementBlockedAt(const C3DVector&,const C3DVector&,bool&,bool&) const{abort();}
float GetTerrainDesirabilityAt(const C3DVector&) const{abort();}
float GetTerrainHeightAt(const C3DVector&) const{abort();}
float GetThemeHeightAt(const C3DVector&) const{abort();}
float FindPosZAt(const C3DVector&,bool) const{abort();}
float FindPosZAtIncludingThemes(const C3DVector&,bool) const{abort();}
float PeekNavigatorRadius(bool use_extra) const{assert(!use_extra); ++RadiusCalls;return Radius;}
C2DVector PeekNavigatorOrientation() const{abort();}
C2DVector PeekNavigatorPosition2D() const{abort();}
C3DVector PeekNavigatorPosition3D() const{abort();}
float PeekNavigatorMaxSpeed(const C3DVector&) const{abort();}
const std::vector<CSteeringAgent const *,std::allocator<CSteeringAgent const *> >& GetNavigatorObstacles() const{abort();}
std::vector<CSteeringAgent const *,std::allocator<CSteeringAgent const *> >& GetNavigatorObstacles(){abort();}
std::vector<CSteeringAgent const *,std::allocator<CSteeringAgent const *> >* GetPNavigatorObstacles(){abort();}
const CSteeringAgent* GetPThingToNotAvoid() const{abort();}
float GetProximityForDirectApproach() const{abort();}
long GetNavigationLevelAt(const C3DVector&) const{abort();}
long GetConstantFPS() const{abort();}
float GetMinPathCost() const{assert(this==ActiveInterface);++MinCalls;return MinCost;}
float GetMaxPathCost() const{assert(this==ActiveInterface);++MaxCalls;return MaxCost;}
bool IsPlayer() const{abort();}
bool IsDead() const{abort();}
float GetForwardNavigationWidthExtension() const{abort();}
CNavigatorExternalInterface* Clone() const{abort();}
};
class FixtureNavigator:public CNavigatorAStar{public:FixtureNavigator(CNavigatorManager&m,const CNavigatorExternalInterface&i):CNavigatorAStar(m,i){}
ENavigatorReturn MoveToPos(const C3DVector&, const C3DVector&, float, C3DVector&, bool, bool, bool, bool, bool, bool, float){abort();}
ENavigatorReturn MoveToPosProximity(const C3DVector&, const C3DVector&, float, float, C3DVector&, bool, bool, bool, bool, bool, bool, float){abort();}
ENavigatorReturn MoveToNavLineOfSightProximity(const C3DVector&, const C3DVector&, float, float, C3DVector&, bool, bool, bool, bool, bool, bool, float){abort();}
C3DVector GetRandomNavigablePos(const C3DVector&, float, bool) const{abort();}
C3DVector GetRandomNavigablePos(const C3DVector&, float, const C2DVector&, float) const{abort();}
bool GetNearestNavigablePosTo(const C3DVector&, float, C3DVector&) const{abort();}
bool CanNavigateToPos(const C3DVector&, const C3DVector&, float, bool) const{abort();}
bool IsNavLineOfSightClear(const C3DVector&, const C3DVector&) const{abort();}
bool IsNewDestinationGoingToCauseRestart(const C3DVector&, float) const{abort();}
const C3DVector& GetCurrentDestination() const{abort();}
void UpdateLastPosition(const C3DVector&){abort();}
void CalculateRouteFromTo(const C3DVector&, const C3DVector&, std::vector<std::pair<C2DVector, unsigned char>, std::allocator<std::pair<C2DVector, unsigned char> > >&){abort();}
void InitialiseFromPreCalculatedRoute(const C3DVector&, const std::vector<std::pair<C2DVector, unsigned char>, std::allocator<std::pair<C2DVector, unsigned char> > >&, const C3DVector&){abort();}
};
CANavQuadTreeNode::~CANavQuadTreeNode(){}
const CSmallVector<const CANavQuadTreeNode*, 8>* CANavQuadTreeNode::GetNeighbours() const{abort();}
CSmallVector<const CANavQuadTreeNode*, 8>* CANavQuadTreeNode::GetNeighbours(){abort();}
bool CANavQuadTreeNode::HasNeighbours() const{abort();}
bool CANavQuadTreeNode::IsNeighbourOf(const CANavQuadTreeNode*) const{abort();}
long CANavQuadTreeNode::GetRegionID() const{abort();}
// Original base slot is pure; concrete blocked node always reports its native type.
ENavQuadTreeNodeType CNavBlockedQuadTreeNode::GetNodeType() const{return NAV_QUAD_TREE_BLOCKED_NODE;}
const CNavRegion* CANavQuadTreeNode::GetRegion() const{abort();}
unsigned char CANavQuadTreeNode::GetPreferabilityCost() const{abort();}
bool CANavQuadTreeNode::IsSwitchable() const{abort();}
bool CANavQuadTreeNode::IsSwitchableOn(unsigned __int64) const{abort();}
const CANavQuadTreeNode* CANavQuadTreeNode::GetLeafNodeAt(const C2DVector&) const{abort();}
bool CANavQuadTreeNode::MakeRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&){abort();}
bool CANavQuadTreeNode::AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&){abort();}
bool CANavQuadTreeNode::RemoveRegionZero(){abort();}
unsigned long CANavQuadTreeNode::GetMemoryUsage(unsigned long&, unsigned long&, unsigned long&, unsigned long&) const{abort();}
CNavigatorExternalInterface::~CNavigatorExternalInterface(){}
CBaseClass::CBaseClass(){}
CBaseClass::~CBaseClass(){}
CBaseObject::CBaseObject(){}
CBaseObject::~CBaseObject(){}
void CBaseObject::Validate()const{abort();}
void CClass::Save(CCharString&){abort();}
CNavigatorBase::CNavigatorBase(CNavigatorManager& m,unsigned long,const CNavigatorExternalInterface& i):PInterface(const_cast<CNavigatorExternalInterface*>(&i)),OnRoute(false),Interrupted(false),NavigationManager(m),SteeringAgent(0){}
CNavigatorBase::~CNavigatorBase(){}
const CANavQuadTreeNode* CNavigatorBase::GetNextNeighbour(const CANavQuadTreeNode&,const CANavQuadTreeNode*,const C2DVector&){abort();}
void CNavigatorBase::CreateLineList(std::vector<C3DVector>&){abort();}
void CNavigatorBase::Interrupt(){abort();}
void CNavigatorBase::CalculateNavigableWidthOfLine(const C3DVector&,const C3DVector&,float&,float&){abort();}
CNavBlockedQuadTreeNode::CNavBlockedQuadTreeNode(unsigned char level,unsigned char layer){Position.X=Position.Y=0;QuadTreeLevel=level;NavLayer=layer;LeafNode=true;Blocked=true;}
CNavigatorAStar::CNavigatorAStar(CNavigatorManager& m,const CNavigatorExternalInterface& i):CNavigatorBase(m,0,i),BlockedStartNode(0,0),BlockedEndNode(0,0),BlockedNodeAskedToGetTo(0,0){}
void CNavigatorAStar::UpdateLastPosition(const C3DVector&){abort();}


long NumberOfPeopleCalculatingRouteDuringMaximumNumberOfStates=0;
long CallsLeftBeforeDisplayingCounters=50;

extern const float DELTA_NOTIONAL_ZERO=0.0001f;
float CANavQuadTreeNode::GetSize() const {
    return 2.0f * (1 << QuadTreeLevel);
}
static void waypoint(std::list<CNavWayPoint>::iterator& i,
                     const std::list<CNavWayPoint>::iterator& end,
                     float x, float y, unsigned char layer) {
    assert(i!=end && i->Position.X==x && i->Position.Y==y && i->NavLayer==layer && i->Removable);
    ++i;
}
int main() {
    unsigned cases=0;
    typedef CNavigatorAStar::CAStarState State;
    for (int bits=0;bits<128;++bits) {
        CNavigatorManager manager;
        FixtureInterface interface;
        FixtureNavigator nav(manager,interface), other(manager,interface);
        CNavBlockedQuadTreeNode first(0,0), last(0,0);
        bool parent=(bits&1)!=0, same=(bits&2)!=0, horizontal=(bits&4)!=0;
        bool new_record=(bits&8)!=0;
        float a=(bits&16)?2.0f:1.0f, b=(bits&32)?2.0f:1.0f;
        first.QuadTreeLevel=(bits&16)?1:0; last.QuadTreeLevel=(bits&32)?1:0;
        first.NavLayer=3; last.NavLayer=same?3:8;
        first.Position=C2DVector(2,5);
        last.Position=C2DVector(2+(horizontal?a+b:0),5+(horizontal?0:a+b));
        State start(&first,0), goal(&last,parent ? &start : 0);
        // Two live states plus one open map copy provide independent maximum statistics.
        start.SetOnOpen();
        nav.States.insert(std::make_pair(1L,start));
        goal.SetOnClosed();
        State::MaximumNumberOfStates=new_record ? 2 : 3;
        State::NumberOfClosedStatesDuringMaximumNumberOfStates=61;
        State::NumberOfOpenStatesDuringMaximumNumberOfStates=62;
        NumberOfPeopleCalculatingRoute=7;
        NumberOfPeopleCalculatingRouteDuringMaximumNumberOfStates=63;
        nav.Route.push_front(CNavWayPoint(C2DVector(-150,42),99,false));
        manager.QueueManager.Navigators.push_back(std::make_pair(1L,(const CNavigatorBase*)&other));
        manager.QueueManager.Navigators.push_back(std::make_pair(2L,(const CNavigatorBase*)&nav));
        manager.QueueManager.Navigators.push_back(std::make_pair(3L,(const CNavigatorBase*)&nav));
        nav.OpenList.Heap.push_back(&goal);
        Radius=(bits&64)?1.0f:0.5f; RadiusCalls=0;
        nav.ConstructFinalRoute(&goal);
        std::list<CNavWayPoint>::iterator i=nav.Route.begin();
        if (parent) {
            waypoint(i,nav.Route.end(),2,5,3);
            if (same) {
                if(a>Radius) waypoint(i,nav.Route.end(),2+(horizontal?a-Radius:0),5+(horizontal?0:a-Radius),3);
                if(b>Radius) waypoint(i,nav.Route.end(),2+(horizontal?a+Radius:0),5+(horizontal?0:a+Radius),3);
            }
        }
        waypoint(i,nav.Route.end(),last.Position.X,last.Position.Y,last.NavLayer);
        assert(i==nav.Route.end() && RadiusCalls==1 && nav.States.size()==0 && nav.OpenList.Size()==0);
        assert(NumberOfPeopleCalculatingRoute==6 && State::MaximumNumberOfStates==3);
        assert(State::NumberOfClosedStatesDuringMaximumNumberOfStates==(new_record?1:61));
        assert(State::NumberOfOpenStatesDuringMaximumNumberOfStates==(new_record?2:62));
        assert(NumberOfPeopleCalculatingRouteDuringMaximumNumberOfStates==(new_record?7:63));
        assert(manager.QueueManager.Navigators.size()==1 && manager.QueueManager.Navigators.front().second==&other);
        ++cases;
    }
    puts("00a1cc30_TEST PASS (128 route cases)");
    return 0;
}

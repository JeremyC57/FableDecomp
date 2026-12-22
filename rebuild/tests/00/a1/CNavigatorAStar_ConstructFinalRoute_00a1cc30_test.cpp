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
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CNAVIGATORASTAR_CTOR_PASS23
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_CSMALLVECTOR_ITERATORS_PASS23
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
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ASTAR_PUSHHEAP_PASS23
#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_CNAVIGATORBASE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CNAVIGATORMANAGER
#define FABLE_RETAIL_CNAVIGATORMANAGER_QUEUE_PASS23
#define FABLE_RETAIL_CNAVIGATORQUEUEMANAGER_REMOVE_DECL
#define FABLE_RETAIL_CPRIORITYQUEUE_API_PASS23
#define FABLE_RETAIL_CNAVIGATORASTAR_SEARCH_PASS23
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_CENTRE
#include "engine/C3DVector.h"
#include "engine/C2DBoxF.h"
#include "engine/CNavigatorExternalInterface.h"
#include "stlport/fable_map.h"
#define private public
#define protected public
#define FABLE_RETAIL_CNAVIGATORMANAGER_GETNODEAT
#include "engine/CNavigatorManager.h"
#include "engine/CNavBlockedQuadTreeNode.h"
#include "engine/CPriorityQueue.h"
#undef private
#undef protected
#define FABLE_RETAIL_CNAVIGATORASTAR_PRECALC_ROUTE
#define FABLE_NAV_ROUTE_TEST_FIXTURE
#include "engine/CNavigatorAStar.h"

#undef private
#undef protected
static const CNavigatorExternalInterface* ActiveInterface;static int MinCalls,MaxCalls;
// Optional debugger-style access uses the MAP addresses of the two original unnamed-namespace symbols.
// The regular test checks the route and every public state counter with the same production object.
static long* people;
static long* people_at_maximum;
long CNavigatorAStar::CAStarState::NumberOfAStarStates=0;
long CNavigatorAStar::CAStarState::NumberOfClosedStates=0;
long CNavigatorAStar::CAStarState::NumberOfOpenStates=0;
long CNavigatorAStar::CAStarState::MaximumNumberOfStates=0;
long CNavigatorAStar::CAStarState::NumberOfClosedStatesDuringMaximumNumberOfStates=0;
long CNavigatorAStar::CAStarState::NumberOfOpenStatesDuringMaximumNumberOfStates=0;
namespace std {
template<class T,class A>template<class F>void list<T,A>::remove_if(F predicate){iterator i=begin();while(i!=end()){iterator current=i++;if(predicate(*current))erase(current);}}
template void list<pair<long,const CNavigatorBase*> >::remove_if<CIsNavigator>(CIsNavigator);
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
long GetNavigationLevelAt(const C3DVector&) const{return 3;}
long GetConstantFPS() const{abort();}
float GetMinPathCost() const{assert(this==ActiveInterface);++MinCalls;return MinCost;}
float GetMaxPathCost() const{assert(this==ActiveInterface);++MaxCalls;return MaxCost;}
bool IsPlayer() const{abort();}
bool IsDead() const{abort();}
float GetForwardNavigationWidthExtension() const{abort();}
CNavigatorExternalInterface* Clone() const{abort();}
};
class CNavRouteFixture:public CNavigatorAStar{public:static int exercise(); CNavRouteFixture(CNavigatorManager&m,const CNavigatorExternalInterface&i):CNavigatorAStar(m,i){}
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
static unsigned char preference;
unsigned char CANavQuadTreeNode::GetPreferabilityCost() const{return preference;}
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



long CallsLeftBeforeDisplayingCounters=50;

extern const float DELTA_NOTIONAL_ZERO=0.0001f;
float CANavQuadTreeNode::GetSize() const {
    return 2.0f * (1 << QuadTreeLevel);
}
// Collaborator implementations for the other public paths in lib_navigator_a_star.
static const CANavQuadTreeNode* node_at_result;
static unsigned goal_calls, query_calls, width_calls;
static C2DVector last_goal, last_next;
const CANavQuadTreeNode* CNavigatorManager::GetNodeAt(const C2DVector&, unsigned char) const {
    ++query_calls;
    return node_at_result;
}
void CSteeringAgent::SetGoal(const C2DVector& goal,const C2DVector& next) {
    ++goal_calls; last_goal=goal; last_next=next;
}
void CNavigatorAStar::CalculateNavigableWidthOfLine(const C3DVector&) { ++width_calls; }
void CNavigatorQueueManager::AddNavigatorToQueue(const CNavigatorBase& nav,bool,float) {
    Navigators.push_back(std::make_pair(1L,&nav));
}
void CNavigatorQueueManager::RemoveNavigatorFromQueue(const CNavigatorBase& nav) { Navigators.remove_if(CIsNavigator(nav)); }
bool CNavigatorQueueManager::IsNavigatorAllowedToCalculateRoute(const CNavigatorBase&) const { return true; }
float __fastcall GFGet2DDistance(const C2DVector& a,const C2DVector& b) {
    const float x=a.X-b.X, y=a.Y-b.Y;
    return (float)sqrt(x*x+y*y);
}
bool CANavQuadTreeNode::operator==(const CANavQuadTreeNode& other) const {
    return Position.X==other.Position.X && Position.Y==other.Position.Y && NavLayer==other.NavLayer;
}
const CNavBlockedQuadTreeNode& CNavBlockedQuadTreeNode::operator=(const CNavBlockedQuadTreeNode& other) {
    Position=other.Position; NavLayer=other.NavLayer; QuadTreeLevel=other.QuadTreeLevel;
    LeafNode=other.LeafNode; Blocked=other.Blocked;
    return *this;
}
namespace std {
template<class I,class D,class T,class C> void __fastcall __adjust_heap(I first,D hole,D len,T value,C compare) {
    D top=hole, child=2*hole+2;
    while (child<len) {
        if (compare(first[child],first[child-1])) --child;
        first[hole]=first[child]; hole=child; child=2*(hole+1);
    }
    if (child==len) {first[hole]=first[child-1];hole=child-1;}
    while (hole>top) {
        D parent=(hole-1)/2;
        if (!compare(first[parent],value)) break;
        first[hole]=first[parent];hole=parent;
    }
    first[hole]=value;
}
template void __fastcall __adjust_heap(CNavigatorAStar::CAStarState**, int, int, CNavigatorAStar::CAStarState*, CAStarStateTotalGreaterThan);
}

static void waypoint(std::list<CNavWayPoint>::iterator& i,
                     const std::list<CNavWayPoint>::iterator& end,
                     float x, float y, unsigned char layer) {
    assert(i!=end && i->Position.X==x && i->Position.Y==y && i->NavLayer==layer && i->Removable);
    ++i;
}
typedef CNavigatorAStar::CAStarState State;
typedef std::pair<const long, State> Entry;
typedef std::_Rb_tree_node<Entry> Node;
typedef std::_Rb_tree<long, Entry, std::_Select1st<Entry>, std::less<long>, std::allocator<Entry> > Tree;



class TestTree : public Tree {
public:
    TestTree() : Tree(std::less<long>(), std::allocator<Entry>()) {}

    void grow(unsigned position, unsigned count, unsigned shape, unsigned flags, Node* parent) {
        if (position >= count)
            return;
        Node* node = _M_header.allocate(1);
        new (&node->_M_value_field) Entry(position, State());
        State& state = node->_M_value_field.second;
        unsigned status = (position + flags) % 3;
        if (status == 1) state.SetOnOpen();
        if (status == 2) state.SetOnClosed();
        node->_M_left = node->_M_right = 0;
        node->_M_parent = parent;
        if (!parent) _M_header._M_data->_M_parent = node;
        else if (shape == 0 || (shape == 2 && position % 2)) parent->_M_left = node;
        else parent->_M_right = node;
        ++_M_node_count;
        if (shape == 2) {
            grow(2*position+1, count, shape, flags, node);
            grow(2*position+2, count, shape, flags, node);
        } else {
            grow(position+1, count, shape, flags, node);
        }
    }
    bool empty_links() {
        return !_M_header._M_data->_M_parent && _M_header._M_data->_M_left == _M_header._M_data &&
            _M_header._M_data->_M_right == _M_header._M_data;
    }
};
static int test_subtrees() {
    unsigned cases = 0;
    for (unsigned count=0; count<25; ++count) {
        for (unsigned shape=0; shape<3; ++shape) {
            for (unsigned flags=0; flags<3; ++flags) {
                TestTree tree;
                tree.grow(0,count,shape,flags,0);
                assert(State::NumberOfAStarStates == count && tree.size() == count);
                long open=0, closed=0;
                for (unsigned i=0; i<count; ++i) {
                    open += ((i+flags)%3 == 1);
                    closed += ((i+flags)%3 == 2);
                }
                assert(State::NumberOfOpenStates == open && State::NumberOfClosedStates == closed);
                tree.clear();
                assert(!tree.size() && tree.empty_links());
                assert(!State::NumberOfAStarStates && !State::NumberOfOpenStates && !State::NumberOfClosedStates);
                tree.clear();
                ++cases;
            }
        }
    }
    printf("00a21640_TEST PASS (%u subtree cases)\n",cases);
    return 0;
}

int CNavRouteFixture::exercise() {
    assert(test_subtrees()==0);
    unsigned cases=0;
    typedef CNavigatorAStar::CAStarState State;
    for (int bits=0;bits<128;++bits) {
        CNavigatorManager manager;
        FixtureInterface interface;
        CNavRouteFixture nav(manager,interface), other(manager,interface);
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
        if (people) *people=7;
        if (people_at_maximum) *people_at_maximum=63;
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
        assert(State::MaximumNumberOfStates==3);
        if (people) assert(*people==6);
        assert(State::NumberOfClosedStatesDuringMaximumNumberOfStates==(new_record?1:61));
        assert(State::NumberOfOpenStatesDuringMaximumNumberOfStates==(new_record?2:62));
        if (people_at_maximum) assert(*people_at_maximum==(new_record?7:63));
        assert(manager.QueueManager.Navigators.size()==1 && manager.QueueManager.Navigators.front().second==&other);
        ++cases;
    }
    for (unsigned count=1; count<=4; ++count) {
        CNavigatorManager manager;
        FixtureInterface interface;
        CNavRouteFixture nav(manager, interface);
        CSteeringAgent steering;
        nav.SteeringAgent=&steering;
        CNavBlockedQuadTreeNode start(0,2), dest(0,3);
        start.Position=C2DVector(1,2);
        dest.Position=C2DVector(4,6);
        C3DVector from, to;
        from.X=1;from.Y=2;from.Z=3;to.X=4;to.Y=6;to.Z=7;
        std::vector<std::pair<C2DVector,unsigned char> > route;
        for (unsigned i=0;i<count;++i) route.push_back(std::make_pair(C2DVector(float(i+8),float(2*i+9)),(unsigned char)(i+2)));
        nav.States.insert(std::make_pair(42L,State(&start,0)));
        manager.QueueManager.Navigators.push_back(std::make_pair(0L,(const CNavigatorBase*)&nav));
        if (people) *people=12;
        node_at_result=&dest;
        width_calls=goal_calls=query_calls=0;
        nav.CNavigatorAStar::InitialiseFromPreCalculatedRoute(from,route,to);
        assert(width_calls==1 && goal_calls==1 && query_calls==1);
        assert(last_goal.X==8 && last_goal.Y==9);
        assert(last_next.X==(count>1?9:8) && last_next.Y==(count>1?11:9));
        assert(nav.States.size()==0 && nav.OpenList.Size()==0 && manager.QueueManager.Navigators.size()==0);
        assert(nav.GoalNode==&dest && nav.NodeAskedToGetTo==&dest && nav.Initialised && nav.OnRoute);
        assert(nav.LastWayPointVisited.X==8 && nav.GotRoute && nav.Culled && !nav.PartWayThroughAStar);
        if (people) assert(*people==11);
        std::list<CNavWayPoint>::iterator p=nav.Route.begin();
        for (unsigned k=0;k<count;++k) waypoint(p,nav.Route.end(),float(k+8),float(2*k+9),(unsigned char)(k+2));
        assert(p==nav.Route.end());
        nav.Initialise(&start,&dest,start.Position,dest.Position,&dest,to,false,false,0);
        assert(nav.States.size()==0 && nav.OpenList.Size()==0 && nav.GotRoute && nav.Culled);
        assert(nav.Route.size()==2 && last_goal.X==4 && last_next.X==4);
        nav.Initialise(&start,&dest,start.Position,dest.Position,&dest,to,true,count%2==0,12.0f);
        assert(nav.States.size()==1 && nav.OpenList.Size()==1 && !nav.GotRoute && !nav.Culled);
        assert(nav.PartWayThroughAStar && manager.QueueManager.Navigators.size()==1);
        if (people) assert(*people==12);
        assert(nav.GetCostFromNodeToNode(&start,&dest,true)==5.0f);
        nav.GoalNode=&start;
        Radius=0.5f;
        assert(nav.CalculateRoute(true));
        assert(nav.GotRoute && nav.States.size()==0 && nav.OpenList.Size()==0);
        assert(nav.Route.size()==1 && manager.QueueManager.Navigators.size()==0);
        if (people) assert(*people==11);
    }
    {
        CNavigatorManager manager;
        FixtureInterface interface;
        CNavRouteFixture nav(manager,interface);
        CNavBlockedQuadTreeNode first(0,2),second(0,2);
        first.Position=C2DVector(3,7);
        for (int axis=0; axis<2; ++axis) for (int direction=-1; direction<=1; direction+=2) {
            for (int lateral=-1; lateral<=1; ++lateral) for (int inset=0; inset<2; ++inset) {
                const float offset=lateral*0.5f, radius=inset*0.25f;
                const float dx=axis ? offset : 2.0f*direction, dy=axis ? 2.0f*direction : offset;
                second.Position=C2DVector(3+dx,7+dy);
                std::pair<C2DVector,C2DVector> cross=nav.GetIntersectionPointsBetweenNodes(first,second,radius);
                assert(cross.first.X==3+dx*(1-radius)*0.5f && cross.first.Y==7+dy*(1-radius)*0.5f);
                assert(cross.second.X==3+dx*(1+radius)*0.5f && cross.second.Y==7+dy*(1+radius)*0.5f);
            }
        }
        ActiveInterface=&interface;MinCost=2.0f;MaxCost=6.0f;
        first.Position=C2DVector(1,2);second.Position=C2DVector(4,6);
        const unsigned char prices[4]={0,64,128,255};
        const float weights[4]={2,4,6,6};
        for (unsigned j=0; j<4; ++j) {
            preference=prices[j];
            assert(nav.GetCostFromNodeToNode(&first,&second,false)==5*weights[j]);
            assert(nav.GetCostFromNodeToNode(&first,&second,true)==5);
        }
    }
    puts("00a1cc30_TEST PASS (128 final routes, 4 navigation sequences, 24 edge intersections and 8 edge costs)");
    return 0;
}
int main(int argc,char** argv) {
    if (argc==3) {
        people = reinterpret_cast<long*>(strtoul(argv[1],0,16));
        people_at_maximum = reinterpret_cast<long*>(strtoul(argv[2],0,16));
    }
    return CNavRouteFixture::exercise();
}
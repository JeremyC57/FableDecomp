// 00a475c0 CNavigatorBase::FindNearestNavigableNode
// Flags: default
// Leaf: ?FindNearestNavigableNode@CNavigatorBase@@IBEPBVCANavQuadTreeNode@@PBV2@0ABVC3DVector@@MPBVCNavigatorManager@@@Z
#define FABLE_RETAIL_C2DVECTOR_ISNONZERO
#define FABLE_RETAIL_C2DVECTOR_ISNONZERO_DIRECT
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_CNAVQUADTREE_SMALLESTNODESIZE
#define FABLE_RETAIL_CNAVREGION_ISCONNECTED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR_GFGET2DDISTANCESQUARED
#define FABLE_RETAIL_CNAVIGATORBASE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CANAVQUADTREENODE_GETSIZE_OUTOFLINE
#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_CNAVIGATORMANAGER
#define FABLE_RETAIL_CNAVIGATORMANAGER_GETNODEAT
#define FABLE_RETAIL_CNAVIGATORMANAGER_SAMEMAP
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_ISNAVIGABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_C2DVECTOR_NORMALISE
#define FABLE_RETAIL_C3DVECTOR_ADD2D
#define FABLE_RETAIL_C3DVECTOR_ADD2D_DIRECT
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CNavigatorManager.h"
#include "engine/CNavigatorBase.h"
#include "engine/CNavQuadTree.h"
#include "engine/CNavRegion.h"

const CANavQuadTreeNode* CNavigatorBase::FindNearestNavigableNode(
    const CANavQuadTreeNode* start_node, const CANavQuadTreeNode* blocked_node,
    const C3DVector& dest_pos, float proximity, const CNavigatorManager* nav_manager) const
{
    const CANavQuadTreeNode* best_node = 0;
    const float smallest_node_size = CNavQuadTree::GetSmallestNodeSize();
    const float half_blocked_node_size = blocked_node->GetSize() * 0.5f;
    float edge_distance = half_blocked_node_size + smallest_node_size * 0.5f;
    bool test_region = start_node && start_node->GetRegionID();
    C2DVector start_pos(start_node ? start_node->GetPosition() : C2DVector(dest_pos));
    C2DVector blocked_pos(blocked_node->GetPosition());
    long blocked_nav_layer = blocked_node->GetNavLayer();
    for (float x = blocked_pos.X - edge_distance; x <= blocked_pos.X + edge_distance; x += smallest_node_size) {
        for (long c1 = -1; c1 <= 1; c1 += 2) {
            C2DVector attempted_pos(x, blocked_pos.Y + c1 * edge_distance);
            if (nav_manager->IsInSameMap(blocked_pos, attempted_pos)) {
                const CANavQuadTreeNode* node = nav_manager->GetNodeAt(attempted_pos, blocked_nav_layer);
                if (node && node->IsNavigable() &&
                    (!test_region || node->GetRegion()->IsConnectedToRegion(*start_node->GetRegion()))) {
                    if (!best_node || (best_node != node &&
                        GFGet2DDistanceSquared(node->GetPosition(), dest_pos) <
                        GFGet2DDistanceSquared(best_node->GetPosition(), dest_pos)))
                        best_node = node;
                }
            }
        }
    }
    for (float y = blocked_pos.Y - half_blocked_node_size + smallest_node_size * 0.5f; y < blocked_pos.Y + edge_distance; y += smallest_node_size) {
        for (long c1 = -1; c1 <= 1; c1 += 2) {
            C2DVector attempted_pos(blocked_pos.X + c1 * edge_distance, y);
            if (nav_manager->IsInSameMap(blocked_pos, attempted_pos)) {
                const CANavQuadTreeNode* node = nav_manager->GetNodeAt(attempted_pos, blocked_nav_layer);
                if (node && node->IsNavigable() &&
                    (!test_region || node->GetRegion()->IsConnectedToRegion(*start_node->GetRegion()))) {
                    if (!best_node || (best_node != node &&
                        GFGet2DDistanceSquared(node->GetPosition(), dest_pos) <
                        GFGet2DDistanceSquared(best_node->GetPosition(), dest_pos)))
                        best_node = node;
                }
            }
        }
    }
    if (best_node)
        return best_node;

    C2DVector vec_from_dest_to_start = start_pos - C2DVector(dest_pos);
    if (vec_from_dest_to_start.IsNonZero()) {
        vec_from_dest_to_start.Normalise();
        float sample_step = smallest_node_size;
        for (float sample_offset = sample_step; sample_offset < proximity;
             sample_step *= 1.5f, sample_offset += sample_step) {
            const CANavQuadTreeNode* possible_node = nav_manager->GetNodeAt(
                dest_pos + vec_from_dest_to_start * sample_offset, blocked_nav_layer);
            if (possible_node && possible_node->IsNavigable() &&
                nav_manager->IsInSameMap(blocked_pos, possible_node->GetPosition()) &&
                (!test_region || possible_node->GetRegion()->IsConnectedToRegion(*start_node->GetRegion())))
                return possible_node;
        }
        const CANavQuadTreeNode* possible_node = nav_manager->GetNodeAt(
            dest_pos + vec_from_dest_to_start * proximity, blocked_nav_layer);
        if (possible_node && possible_node->IsNavigable() &&
            nav_manager->IsInSameMap(blocked_pos, possible_node->GetPosition()) &&
            (!test_region || possible_node->GetRegion()->IsConnectedToRegion(*start_node->GetRegion())))
            return possible_node;
    }

    C2DVector poss_pos_at_start;
    if (start_node && start_node->IsNavigable() &&
        IsAnyPartOfNodeWithinDistOfPos(start_node, proximity, dest_pos, poss_pos_at_start) &&
        nav_manager->IsInSameMap(blocked_pos, poss_pos_at_start))
        return start_node;

    edge_distance = half_blocked_node_size + smallest_node_size * 1.5f;
    for (long c1 = -1; c1 <= 1; c1 += 2) {
        C2DVector attempted_pos(blocked_pos.X, blocked_pos.Y + c1 * edge_distance);
        if (nav_manager->IsInSameMap(blocked_pos, attempted_pos)) {
            const CANavQuadTreeNode* node = nav_manager->GetNodeAt(attempted_pos, blocked_nav_layer);
            if (node && node->IsNavigable() &&
                (!test_region || node->GetRegion()->IsConnectedToRegion(*start_node->GetRegion()))) {
                if (!best_node || (best_node != node &&
                    GFGet2DDistanceSquared(node->GetPosition(), dest_pos) <
                    GFGet2DDistanceSquared(best_node->GetPosition(), dest_pos)))
                    best_node = node;
            }
        }
        attempted_pos = C2DVector(blocked_pos.X + c1 * edge_distance, blocked_pos.Y);
        if (nav_manager->IsInSameMap(blocked_pos, attempted_pos)) {
            const CANavQuadTreeNode* node = nav_manager->GetNodeAt(attempted_pos, blocked_nav_layer);
            if (node && node->IsNavigable() &&
                (!test_region || node->GetRegion()->IsConnectedToRegion(*start_node->GetRegion()))) {
                if (!best_node || (best_node != node &&
                    GFGet2DDistanceSquared(node->GetPosition(), dest_pos) <
                    GFGet2DDistanceSquared(best_node->GetPosition(), dest_pos)))
                    best_node = node;
            }
        }
    }
    if (best_node)
        return best_node;
    return 0;
}

#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "engine/CNavigatorExternalInterface.h"
enum ENavigatorReturn { TestUnusedResult };

const float DELTA_NOTIONAL_ZERO = 0.0001f;
float FABLE_FASTCALL CNavQuadTree::GetSmallestNodeSize() { return 0.5f; }
float CANavQuadTreeNode::GetSize() const { return 1.0f; }
C2DVector& C2DVector::Normalise() {
    float length = (float)sqrt(X*X+Y*Y);
    X /= length; Y /= length; return *this;
}
CBaseObject::CBaseObject() : IntelligentPointer(0) {}
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseObject::~CBaseObject() {}
void CBaseObject::Validate() const {}
void CClass::Save(CCharString&) {}
CNavigatorBase::CNavigatorBase(CNavigatorManager& m,unsigned long,const CNavigatorExternalInterface&)
    : PInterface(0), OnRoute(false), Interrupted(false), NavigationManager(m), SteeringAgent(0) {}
CNavigatorBase::~CNavigatorBase() {}
CNavigatorExternalInterface::~CNavigatorExternalInterface() {}
CNavRegion::CNavRegion(long id,long) : RegionID(id), MostRecentSearchID(0) {}
bool CNavRegion::IsConnectedToRegion(const CNavRegion& region) const {
    return RegionID==region.RegionID;
}
class ExternalFixture : public CNavigatorExternalInterface { public:
bool IsMovementBlockedAt(const C3DVector&,const C3DVector&,bool&,bool&) const { return 0; }
float GetTerrainDesirabilityAt(const C3DVector&) const { return 0; }
float GetTerrainHeightAt(const C3DVector&) const { return 0; }
float GetThemeHeightAt(const C3DVector&) const { return 0; }
float FindPosZAt(const C3DVector&,bool) const { return 0; }
float FindPosZAtIncludingThemes(const C3DVector&,bool) const { return 0; }
float PeekNavigatorRadius(bool) const { return 0; }
C2DVector PeekNavigatorOrientation() const { return C2DVector(); }
C2DVector PeekNavigatorPosition2D() const { return C2DVector(); }
C3DVector PeekNavigatorPosition3D() const { return C3DVector(); }
float PeekNavigatorMaxSpeed(const C3DVector&) const { return 0; }
const std::vector<CSteeringAgent const *,std::allocator<CSteeringAgent const *> >& GetNavigatorObstacles() const { abort(); }
std::vector<CSteeringAgent const *,std::allocator<CSteeringAgent const *> >& GetNavigatorObstacles() { abort(); }
std::vector<CSteeringAgent const *,std::allocator<CSteeringAgent const *> >* GetPNavigatorObstacles() { return 0; }
const CSteeringAgent* GetPThingToNotAvoid() const { return 0; }
float GetProximityForDirectApproach() const { return 0; }
long GetNavigationLevelAt(const C3DVector&) const { return 0; }
long GetConstantFPS() const { return 0; }
float GetMinPathCost() const { return 0; }
float GetMaxPathCost() const { return 0; }
bool IsPlayer() const { return 0; }
bool IsDead() const { return 0; }
float GetForwardNavigationWidthExtension() const { return 0; }
CNavigatorExternalInterface* Clone() const { return 0; }
};
const CANavQuadTreeNode* CNavigatorBase::GetNextNeighbour(const CANavQuadTreeNode&, const CANavQuadTreeNode*, const C2DVector&) { return 0; }
void CNavigatorBase::CreateLineList(std::vector<C3DVector, std::allocator<C3DVector> >&) {  }
void CNavigatorBase::Interrupt() {  }
void CNavigatorBase::CalculateNavigableWidthOfLine(const C3DVector&, const C3DVector&, float&, float&) {  }
class NavigatorFixture : public CNavigatorBase { public:
    NavigatorFixture(CNavigatorManager& m,const ExternalFixture& e): CNavigatorBase(m,0,e) {}
    using CNavigatorBase::FindNearestNavigableNode;
ENavigatorReturn MoveToPos(const C3DVector&, const C3DVector&, float, C3DVector&, bool, bool, bool, bool, bool, bool, float) { return TestUnusedResult; }
ENavigatorReturn MoveToPosProximity(const C3DVector&, const C3DVector&, float, float, C3DVector&, bool, bool, bool, bool, bool, bool, float) { return TestUnusedResult; }
ENavigatorReturn MoveToNavLineOfSightProximity(const C3DVector&, const C3DVector&, float, float, C3DVector&, bool, bool, bool, bool, bool, bool, float) { return TestUnusedResult; }
C3DVector GetRandomNavigablePos(const C3DVector&, float, bool) const { return C3DVector(); }
C3DVector GetRandomNavigablePos(const C3DVector&, float, const C2DVector&, float) const { return C3DVector(); }
bool GetNearestNavigablePosTo(const C3DVector&, float, C3DVector&) const { return 0; }
bool CanNavigateToPos(const C3DVector&, const C3DVector&, float, bool) const { return 0; }
bool IsNavLineOfSightClear(const C3DVector&, const C3DVector&) const { return 0; }
bool IsNewDestinationGoingToCauseRestart(const C3DVector&, float) const { return 0; }
const C3DVector& GetCurrentDestination() const { abort(); }
void UpdateLastPosition(const C3DVector&) {  }
void CalculateRouteFromTo(const C3DVector&, const C3DVector&, std::vector<std::pair<C2DVector, unsigned char>, std::allocator<std::pair<C2DVector, unsigned char> > >&) {  }
void InitialiseFromPreCalculatedRoute(const C3DVector&, const std::vector<std::pair<C2DVector, unsigned char>, std::allocator<std::pair<C2DVector, unsigned char> > >&, const C3DVector&) {  }
};
CANavQuadTreeNode::~CANavQuadTreeNode() {}
const CSmallVector<const CANavQuadTreeNode*, 8>* CANavQuadTreeNode::GetNeighbours() const { return 0; }
CSmallVector<const CANavQuadTreeNode*, 8>* CANavQuadTreeNode::GetNeighbours() { return 0; }
bool CANavQuadTreeNode::HasNeighbours() const { return 0; }
bool CANavQuadTreeNode::IsNeighbourOf(const CANavQuadTreeNode*) const { return 0; }
long CANavQuadTreeNode::GetRegionID() const { return 0; }
ENavQuadTreeNodeType CANavQuadTreeNode::GetNodeType() const { return ENavQuadTreeNodeType(1); }
const CNavRegion* CANavQuadTreeNode::GetRegion() const { return 0; }
unsigned char CANavQuadTreeNode::GetPreferabilityCost() const { return 0; }
bool CANavQuadTreeNode::IsSwitchable() const { return 0; }
bool CANavQuadTreeNode::IsSwitchableOn(unsigned __int64) const { return 0; }
const CANavQuadTreeNode* CANavQuadTreeNode::GetLeafNodeAt(const C2DVector&) const { return 0; }
bool CANavQuadTreeNode::MakeRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&) { return 0; }
bool CANavQuadTreeNode::AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&) { return 0; }
bool CANavQuadTreeNode::RemoveRegionZero() { return 0; }
unsigned long CANavQuadTreeNode::GetMemoryUsage(unsigned long&, unsigned long&, unsigned long&, unsigned long&) const { return 0; }

class NodeFixture : public CANavQuadTreeNode {
public:
    const CNavRegion* region;
    void set(float x,float y,bool blocked,const CNavRegion& r) {
        Position=C2DVector(x,y); Blocked=blocked; NavLayer=7; LeafNode=true; QuadTreeLevel=1; region=&r;
    }
    virtual const CNavRegion* GetRegion() const { return region; }
    virtual long GetRegionID() const { return region->RegionID; }
};

struct Lookup { float x,y; const CANavQuadTreeNode* result; };
static Lookup responses[12];
static int used, wrongLayer, queryCount, proximityCalls;
static float rejectX,rejectY;
static bool hasRejectedPoint,nearStart;
static void reset() { used=wrongLayer=queryCount=proximityCalls=0; hasRejectedPoint=nearStart=false; }
static void respond(float x,float y,const CANavQuadTreeNode* result) {
    responses[used].x=x; responses[used].y=y; responses[used++].result=result;
}
static void reject(float x,float y) { hasRejectedPoint=true; rejectX=x; rejectY=y; }
const CANavQuadTreeNode* CNavigatorManager::GetNodeAt(const C2DVector& p,unsigned char layer) const {
    if (layer!=7) ++wrongLayer;
    ++queryCount;
    for(int i=0;i<used;++i) if(p.X==responses[i].x && p.Y==responses[i].y) return responses[i].result;
    return 0;
}
bool CNavigatorManager::IsInSameMap(const C2DVector& origin,const C2DVector& p) const {
    if(origin.X!=0 || origin.Y!=0) abort();
    return !(hasRejectedPoint && p.X==rejectX && p.Y==rejectY);
}
bool CNavigatorBase::IsAnyPartOfNodeWithinDistOfPos(const CANavQuadTreeNode*,float,const C3DVector&,C2DVector& out) const {
    ++proximityCalls; out=C2DVector(9,1); return nearStart;
}
int main() {
    ExternalFixture external; CNavigatorManager manager; NavigatorFixture nav(manager,external);
    CNavRegion connected(1,0), separate(2,0), untested(0,0);
    NodeFixture start,blocked,farther,nearer,other,wall;
    blocked.set(0,0,true,connected); farther.set(1,0,false,connected); nearer.set(3,0,false,connected);
    other.set(2,1,false,separate); wall.set(3,1,true,connected);
    C3DVector dest(4,0,31);
    const float points[][2]={{-.75f,-.75f},{-.75f,.75f},{-.25f,-.75f},{-.25f,.75f},
        {.25f,-.75f},{.25f,.75f},{.75f,-.75f},{.75f,.75f},{-.75f,-.25f},{.75f,-.25f},
        {-.75f,.25f},{.75f,.25f},{0,-1.25f},{-1.25f,0},{0,1.25f},{1.25f,0}};
    for(int p=0;p<16;++p) for(int c=0;c<6;++c) {
        reset(); start.set(12,0,false,c==5?untested:connected);
        const NodeFixture* node=c==1?&wall:c>=4?&other:&nearer;
        if(c!=3) respond(points[p][0],points[p][1],node);
        if(c==2) reject(points[p][0],points[p][1]);
        const CANavQuadTreeNode* expected=(c==0 || c==5)?node:0;
        if(nav.FindNearestNavigableNode(&start,&blocked,dest,3,&manager)!=expected || wrongLayer) return 1;
    }
    // The closest node wins inside each ring. Equal distances keep the first result.
    start.set(12,0,false,connected);
    for(int ring=0;ring<2;++ring) for(int choice=0;choice<4;++choice) {
        reset(); int first=ring?12:0, second=ring?15:11;
        respond(points[first][0],points[first][1],choice==1?&nearer:&farther);
        NodeFixture tie; tie.set(7,0,false,connected);
        const NodeFixture* next=choice==0?&nearer:choice==1?&farther:choice==2?&farther:&tie;
        respond(points[second][0],points[second][1],next);
        if(nav.FindNearestNavigableNode(&start,&blocked,dest,3,&manager)!=(choice<2?&nearer:&farther) || wrongLayer) return 2;
    }
    // Directed samples advance by 0.5, 0.75 and 1.125, then test the exact limit.
    const float offsets[]={.5f,1.25f,2.375f,3};
    for(int step=0;step<4;++step) for(int choice=0;choice<5;++choice) {
        reset(); start.set(12,0,false,choice==4?untested:connected);
        const NodeFixture* n=choice==1?&wall:choice>=3?&other:&nearer;
        respond(4+offsets[step],0,n);
        if(choice==2) reject(n->GetPosition().X,n->GetPosition().Y);
        const NodeFixture* expected=(choice==0 || choice==4)?n:0;
        if(nav.FindNearestNavigableNode(&start,&blocked,dest,3,&manager)!=expected || wrongLayer) return 3;
    }
    for(int mode=0;mode<5;++mode) {
        reset(); start.set(4,0,mode==2,connected); nearStart=(mode!=1);
        if(mode==3) reject(9,1);
        const NodeFixture* initial=mode==4?0:&start;
        if(nav.FindNearestNavigableNode(initial,&blocked,dest,0,&manager)!=(mode==0?&start:0) ||
          proximityCalls!=(initial && mode!=2?1:0) || queryCount!=(mode==0?12:16) || wrongLayer) return 4;
    }
    puts("00a475c0_TEST PASS"); return 0;
}
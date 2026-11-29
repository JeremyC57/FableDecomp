#define FABLE_RETAIL_CNAVIGATORFLYER_CTOR_PASS31
// 00a19430 CNavigatorFlyer::GetRandomNavigablePos
// Leaf: ?GetRandomNavigablePos@CNavigatorFlyer@@UBE?AVC3DVector@@ABV2@M_N@Z
// Flags: none
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_PAREN_SQUARES_XYZ
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D_SQUARED_SUM
#define FABLE_RETAIL_FLYER_RANDOM_PASS29
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_C3DVECTOR_ROTATE_ANGLES
#define FABLE_RETAIL_C3DVECTOR_SUBTRACT_ASSIGN
#define FABLE_RETAIL_C2DVECTOR_GFGET2DDISTANCESQUARED
#define FABLE_RETAIL_CNAVIGATORBASE_FINDPOSZ_PASS26
#define FABLE_RETAIL_CNAVIGATORBASE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CANAVQUADTREENODE_GETSIZE_OUTOFLINE
#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_CNAVIGATORBASE_HEIGHTTHEMES
#define FABLE_RETAIL_CNAVIGATORFLYER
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
#include "engine/CNavigatorFlyer.h"
#include "engine/CNavigatorManager.h"
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_CSMALLVECTOR_ITERATORS_PASS23
#include "engine/CNavNavigableLeafNode.h"
namespace { extern C3DVector ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM; }
float FABLE_FASTCALL GFFloatRandom(float,unsigned long*);
unsigned long FABLE_FASTCALL GFRandom(unsigned long,unsigned long*);
C3DVector CNavigatorFlyer::GetRandomNavigablePos(const C3DVector& current_pos,float dist_to_keep_within,bool pos_is_navigator_pos)const {
 const CNavigatorManager* nav_manager=&NavigationManager;
 const CANavQuadTreeNode* start_node=nav_manager->GetNodeAt(C2DVector(current_pos),0);
 if (!start_node) return current_pos;
 if (!start_node->IsNavigable()) {
  const CANavQuadTreeNode* near_node=FindNearestNavigableNode(start_node,start_node,current_pos,dist_to_keep_within,nav_manager);
  if (!near_node) return current_pos;
  C3DVector random_pos(near_node->GetPosition().X,near_node->GetPosition().Y,0);
  if(GFGet2DDistanceSquared(current_pos,random_pos)>dist_to_keep_within*dist_to_keep_within) {
   C2DVector vec_to_rand_pos(random_pos-current_pos);vec_to_rand_pos.Normalise();vec_to_rand_pos*=dist_to_keep_within;random_pos=current_pos+vec_to_rand_pos;
  }
  random_pos.Z=FindPosZAt(random_pos+ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM,true); return random_pos;
 }
 C3DVector rand_direction(0,1,0);rand_direction.Rotate(GFFloatRandom(1,GetSeed()),0);
 C3DVector random_pos=current_pos+rand_direction*dist_to_keep_within;
 const CANavQuadTreeNode* rand_node=nav_manager->GetNodeAt(C2DVector(random_pos),start_node->GetNavLayer());
 if (!rand_node||start_node->GetRegionID()!=rand_node->GetRegionID()||!rand_node->IsNavigable()||!nav_manager->IsInSameMap(current_pos,random_pos)) {
  bool find_position_in_same_node=true;
  if (start_node->HasNeighbours()) {
   const CSmallVector<const CANavQuadTreeNode*,8>* neighbours=start_node->GetNeighbours();
   unsigned long index=GFRandom(neighbours->size(),GetSeed());
   C2DVector pos2d=(*neighbours)[index]->GetPosition();
   random_pos.Initialise(pos2d.X,pos2d.Y,current_pos.Z);
   if (NavigationManager.IsInSameMap(current_pos,random_pos)) find_position_in_same_node=false;
  }
  if(find_position_in_same_node){
   float rand_x=GFFloatRandom(start_node->GetSize(),GetSeed()),rand_y=GFFloatRandom(start_node->GetSize(),GetSeed());
   random_pos.Initialise(start_node->GetPosition().X-start_node->GetSize()+rand_x,start_node->GetPosition().Y-start_node->GetSize()+rand_y,0);
  }
  C3DVector difference=random_pos-current_pos; float distance_away=difference.GetMagnitude2D();
  if(distance_away>dist_to_keep_within){difference.Normalise();difference*=dist_to_keep_within;random_pos=current_pos+difference;}
 }
 random_pos.Z=FindPosZAt(random_pos+ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM,true);return random_pos;
}

#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
enum ENavigatorReturn { TestUnusedResult };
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
CNavigatorBase::CNavigatorBase(CNavigatorManager& m,unsigned long,const CNavigatorExternalInterface& e)
    : PInterface(const_cast<CNavigatorExternalInterface*>(&e)), OnRoute(false), Interrupted(false), NavigationManager(m), SteeringAgent(0) {}
CNavigatorBase::~CNavigatorBase() {}
CNavigatorExternalInterface::~CNavigatorExternalInterface() {}
static int queries;
class ExternalFixture : public CNavigatorExternalInterface { public:
bool IsMovementBlockedAt(const C3DVector&,const C3DVector&,bool&,bool&) const { return 0; }
float GetTerrainDesirabilityAt(const C3DVector&) const { return 0; }
float GetTerrainHeightAt(const C3DVector&) const { return 0; }
float GetThemeHeightAt(const C3DVector&) const { return 0; }
float FindPosZAt(const C3DVector& v,bool inMap) const { if(!inMap) abort(); ++queries;return 2*v.X+3*v.Y+v.Z+1; }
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

ENavigatorReturn CNavigatorFlyer::MoveToPos(const C3DVector&, const C3DVector&, float, C3DVector&, bool, bool, bool, bool, bool, bool, float) { return TestUnusedResult; }
ENavigatorReturn CNavigatorFlyer::MoveToPosProximity(const C3DVector&, const C3DVector&, float, float, C3DVector&, bool, bool, bool, bool, bool, bool, float) { return TestUnusedResult; }
ENavigatorReturn CNavigatorFlyer::MoveToNavLineOfSightProximity(const C3DVector&, const C3DVector&, float, float, C3DVector&, bool, bool, bool, bool, bool, bool, float) { return TestUnusedResult; }
C3DVector CNavigatorFlyer::GetRandomNavigablePos(const C3DVector&, float, const C2DVector&, float) const { return C3DVector(); }
bool CNavigatorFlyer::GetNearestNavigablePosTo(const C3DVector&, float, C3DVector&) const { return 0; }
bool CNavigatorFlyer::CanNavigateToPos(const C3DVector&, const C3DVector&, float, bool) const { return 0; }
bool CNavigatorFlyer::IsNavLineOfSightClear(const C3DVector&, const C3DVector&) const { return 0; }
bool CNavigatorFlyer::IsNewDestinationGoingToCauseRestart(const C3DVector&, float) const { return 0; }
const C3DVector& CNavigatorFlyer::GetCurrentDestination() const { abort(); }
void CNavigatorFlyer::UpdateLastPosition(const C3DVector&) {  }
void CNavigatorFlyer::CalculateRouteFromTo(const C3DVector&, const C3DVector&, std::vector<std::pair<C2DVector, unsigned char>, std::allocator<std::pair<C2DVector, unsigned char> > >&) {  }
void CNavigatorFlyer::InitialiseFromPreCalculatedRoute(const C3DVector&, const std::vector<std::pair<C2DVector, unsigned char>, std::allocator<std::pair<C2DVector, unsigned char> > >&, const C3DVector&) {  }

CNavigatorFlyer::CNavigatorFlyer(CNavigatorManager& m,const CNavigatorExternalInterface& e)
    : CNavigatorBase(m,0,e) {}
CNavigatorFlyer::~CNavigatorFlyer() {}
class FlyerFixture : public CNavigatorFlyer {
public:
    FlyerFixture(CNavigatorManager& m,const CNavigatorExternalInterface& e): CNavigatorFlyer(m,e) {}
};
template<class T,int N> CSmallVector<T,N>::CSmallVector():Start(0),Size(0) {}
template<class T,int N> CSmallVector<T,N>::~CSmallVector() {}
class Neighbours : public CSmallVector<const CANavQuadTreeNode*,8> {
public:
    void set(const CANavQuadTreeNode** nodes) {Start=nodes; Size=2;}
};
class Node : public CANavQuadTreeNode {
public:
    long group; bool has; Neighbours neighbours;
    void set(float x,float y,bool nav) { Position=C2DVector(x,y); Blocked=!nav; NavLayer=3; QuadTreeLevel=1; LeafNode=true; group=1; has=false; }
    virtual long GetRegionID() const {return group;}
    virtual bool HasNeighbours() const {return has;}
    virtual const CSmallVector<const CANavQuadTreeNode*,8>* GetNeighbours() const {return &neighbours;}
};
static const Node *initialNode,*nearestNode,*targetNode;
static unsigned long seed,rng_calls;
static int lookups,maps;
static bool firstMap,secondMap;
namespace { C3DVector ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM(2,-3,4); }
float FABLE_FASTCALL GFFloatRandom(float range,unsigned long* state) {if(state!=&seed)abort();++rng_calls;return range*(((*state)++%4+1)*.2f);}
unsigned long FABLE_FASTCALL GFRandom(unsigned long n,unsigned long* state) {if(n!=2 || state!=&seed)abort();++rng_calls;return (*state)++%n;}
unsigned long* CNavigatorBase::GetSeed() const {return &seed;}
const CANavQuadTreeNode* CNavigatorBase::FindNearestNavigableNode(const CANavQuadTreeNode* a,const CANavQuadTreeNode* b,const C3DVector&,float,const CNavigatorManager* m) const {
    if(a!=initialNode || b!=a || m!=&NavigationManager)abort(); return nearestNode;
}
const CANavQuadTreeNode* CNavigatorManager::GetNodeAt(const C2DVector&,unsigned char layer) const {
    if(layer!=(lookups?3:0))abort();return ++lookups==1?initialNode:targetNode;
}
bool CNavigatorManager::IsInSameMap(const C2DVector&,const C2DVector&) const { return ++maps==1?firstMap:secondMap; }
float CANavQuadTreeNode::GetSize() const {return 5;}
void C3DVector::Rotate(float a,float b) {if(b!=0)abort();float x=X;X=x*(float)cos(a)-Y*(float)sin(a);Y=x*(float)sin(a)+Y*(float)cos(a);}
unsigned long GFastOneOverSqrtTable[128];
static void buildTable() {
 for(unsigned long i=0;i<128;++i){
    unsigned long bits=(((i&64)?127UL:126UL)<<23)|((i&63)<<17)|0x10000UL;
    float midpoint;memcpy(&midpoint,&bits,4);float scale=1.0f/(float)sqrt(midpoint);
    memcpy(&bits,&scale,4);GFastOneOverSqrtTable[i]=(bits>>15)&255;
 }
}
static bool close(float a,float b) {return fabs(a-b)<.003;}
int main(){
 buildTable(); CNavigatorManager m;ExternalFixture external;FlyerFixture f(m,external);
 for(int mask=0;mask<512;++mask)for(int init=0;init<4;++init)for(int k=0;k<3;++k){
  Node nodes[5];nodes[0].set(1,4,(mask&2)!=0);nodes[1].set(6,7,true);nodes[2].set(0,0,(mask&32)!=0);
  nodes[2].group=mask&16?1:2;nodes[3].set(3,7,true);nodes[4].set(-1,2,true);
  nodes[0].has=(mask&128)!=0;const CANavQuadTreeNode* pair[2]={nodes+3,nodes+4};nodes[0].neighbours.set(pair);
  nearestNode=mask&4?nodes+1:0;lookups=maps=queries=0;initialNode=mask&1?nodes:0;targetNode=mask&8?nodes+2:0;
  firstMap=(mask&64)!=0;secondMap=(mask&256)!=0;seed=init;rng_calls=0;float r=k?float(k*5):.5f;C3DVector pos(2,1,3);
  C3DVector value=f.GetRandomNavigablePos(pos,r,(mask&16)!=0);
  double x=pos.X,y=pos.Y,z=pos.Z;unsigned long n=init;int maps=0;bool queried=false;
  if(initialNode && (!nodes[0].IsNavigable()?nearestNode!=0:true)){
   queried=true;
   if(!nodes[0].IsNavigable()){x=6;y=7;z=0;double len=sqrt(52.);if(len>r){x=2+4*r/len;y=1+6*r/len;z=3;}}
   else{
    float a=((n++%4)+1)*.2f;x=2-sin(a)*r;y=1+cos(a)*r;
    bool valid=targetNode&&nodes[0].group==nodes[2].group&&nodes[2].IsNavigable();
    if(valid){++maps;valid=firstMap;}
    if(!valid){
     bool use_neighbour=false;
     if(nodes[0].has){unsigned int i=n++%2;x=nodes[i+3].GetPosition().X;y=nodes[i+3].GetPosition().Y;z=3;use_neighbour=(++maps==1)?firstMap:secondMap;}
     if(!use_neighbour){x=-4+5*((n++%4+1)*.2f);y=-1+5*((n++%4+1)*.2f);z=0;}
     double dx=x-2,dy=y-1,dz=z-3,xy=sqrt(dx*dx+dy*dy);
     if(xy>r){double scale=r/sqrt(dx*dx+dy*dy+dz*dz);x=2+dx*scale;y=1+dy*scale;z=3+dz*scale;}
    }
   }
   z=(x+2)*2+(y-3)*3+z+5;
  }
  if(!close(value.X,(float)x)||!close(value.Y,(float)y)||!close(value.Z,(float)z)||queries!=int(queried)||::maps!=maps||seed!=n||rng_calls!=n-init){printf("mask %d seed %d k %d\n",mask,init,k);return 1;}
 }
 puts("00a19430_TEST PASS");return 0;
}
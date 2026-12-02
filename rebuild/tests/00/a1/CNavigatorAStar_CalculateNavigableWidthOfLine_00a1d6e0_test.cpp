#define FABLE_NAV_ROUTE_TEST_FIXTURE
#define FABLE_RETAIL_CNAVIGATORASTAR_CTOR_PASS23
#define FABLE_RETAIL_CSBIAGENTS_PROCESS_PASS28
#define FABLE_RETAIL_NAV_WIDTH_PASS30
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_NAV_NODETYPE_ORIGINAL_POLYMORPHISM_PASS23
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_CANAVQUADTREENODE_GENERATOR_CTOR
#define FABLE_RETAIL_NAV_WIDTH_NODE_DTOR_PASS30
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_CNAVIGATORASTAR_MOVETOWARD_PASS26
#define FABLE_RETAIL_C2DLINEF_SQUAREDDIST
#define FABLE_RETAIL_CANAVQUADTREENODE_AREA_OUTOFLINE
#define FABLE_RETAIL_CSTEERINGAGENT_ACCESSORS
#define FABLE_RETAIL_C2DVECTOR_EQUAL
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MULTIMAP_BEGIN_END
#define FABLE_RETAIL_STLP_TREE_INSERT_EQUAL_BODY
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ITERATOR_TRAITS
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_IF
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_INITIALISE
#define FABLE_RETAIL_C2DVECTOR_NORMALISE
#define FABLE_RETAIL_C2DVECTOR_ISNONZERO_FORCEINLINE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CANAVQUADTREENODE_ISNAVIGABLE
#define FABLE_RETAIL_CANAVQUADTREENODE_GETSIZE_OUTOFLINE
#define FABLE_RETAIL_CNAVIGATORMANAGER
#define FABLE_RETAIL_CNAVIGATORMANAGER_GETNODEAT
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_CNAVQUADTREE_SMALLESTNODESIZE
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_CNAVIGATORBASE_ORIGINAL_ACCESS
#define FABLE_RETAIL_C2DVECTOR_GFGET2DDISTANCESQUARED
#include "engine/CNavigatorExternalInterface.h"
#include <math.h>
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/C2DLineF.h"
#include "engine/CANavQuadTreeNode.h"
#include "engine/CNavBlockedQuadTreeNode.h"
#include "engine/CNavigatorManager.h"
#include "engine/CNavQuadTree.h"
#include "engine/C3DVector.h"
#include "engine/ENavigatorReturn.h"
#include "engine/CNavigatorBase.h"

#include "engine/CNavigatorAStar.h"
#include "engine/GFDebugPDynamicCast.h"
#include "engine/value_equals.h"
#include "stlport/fable_algorithm.h"

#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
const float DELTA_NOTIONAL_ZERO=0.0001f;

CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
const CSmallVector<const CANavQuadTreeNode*,8>* CANavQuadTreeNode::GetNeighbours()const{return 0;}
CSmallVector<const CANavQuadTreeNode*,8>* CANavQuadTreeNode::GetNeighbours(){return 0;}
bool CANavQuadTreeNode::HasNeighbours()const{return false;}
bool CANavQuadTreeNode::IsNeighbourOf(const CANavQuadTreeNode*)const{return false;}
long CANavQuadTreeNode::GetRegionID()const{return 0;}
const CNavRegion* CANavQuadTreeNode::GetRegion()const{return 0;}
unsigned char CANavQuadTreeNode::GetPreferabilityCost()const{return 0;}
bool CANavQuadTreeNode::IsSwitchable()const{return false;}
bool CANavQuadTreeNode::IsSwitchableOn(unsigned __int64)const{return false;}
const CANavQuadTreeNode* CANavQuadTreeNode::GetLeafNodeAt(const C2DVector&)const{return this;}
bool CANavQuadTreeNode::MakeRegion(const CNavRegion*,std::list<CANavQuadTreeNode*>&){return false;}
bool CANavQuadTreeNode::AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion*,std::list<CANavQuadTreeNode*>&){return false;}
bool CANavQuadTreeNode::RemoveRegionZero(){return false;}
unsigned long CANavQuadTreeNode::GetMemoryUsage(unsigned long&,unsigned long&,unsigned long&,unsigned long&)const{return 0;}
void CANavQuadTreeNode::SetUpNeighboursWithLeaf(ENavQuadTreeNeighbours,CANavQuadTreeNode*){}
void CANavQuadTreeNode::SetUpNeighbours(ENavQuadTreeNeighbours,CANavQuadTreeNode*){}
void CANavQuadTreeNode::CalculateChildrenNeighbours(){}
void CANavQuadTreeNode::RemoveNeighbours(){}
void CANavQuadTreeNode::AddToIndexTable(long&,std::map<const CANavQuadTreeNode*,long>&)const{}
void CANavQuadTreeNode::SaveToFile(CAFile&,const std::map<const CANavQuadTreeNode*,long>&,bool,const C2DVector&)const{}
void CANavQuadTreeNode::ConvertIndexesToPointers(const std::map<long,CANavQuadTreeNode*>&){}
bool CNavBlockedQuadTreeNode::HasNeighbours()const{return false;}
long CNavBlockedQuadTreeNode::GetRegionID()const{return 0;}
const CANavQuadTreeNode* CNavBlockedQuadTreeNode::GetLeafNodeAt(const C2DVector&)const{return this;}
bool CNavBlockedQuadTreeNode::MakeRegion(const CNavRegion*,std::list<CANavQuadTreeNode*>&){return false;}
bool CNavBlockedQuadTreeNode::AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion*,std::list<CANavQuadTreeNode*>&){return false;}
bool CNavBlockedQuadTreeNode::RemoveRegionZero(){return false;}
unsigned long CNavBlockedQuadTreeNode::GetMemoryUsage(unsigned long&,unsigned long&,unsigned long&,unsigned long&)const{return 0;}
void CNavBlockedQuadTreeNode::AddToIndexTable(long&,std::map<const CANavQuadTreeNode*,long>&)const{}
void CNavBlockedQuadTreeNode::SaveToFile(CAFile&,const std::map<const CANavQuadTreeNode*,long>&,bool,const C2DVector&)const{}
void CNavBlockedQuadTreeNode::ConvertIndexesToPointers(const std::map<long,CANavQuadTreeNode*>&){}
ENavQuadTreeNodeType CNavBlockedQuadTreeNode::GetNodeType()const{return NAV_QUAD_TREE_BLOCKED_NODE;}
CNavBlockedQuadTreeNode::CNavBlockedQuadTreeNode(unsigned char level,unsigned char layer):
 CANavQuadTreeNode(C2DVector(-1,-1),level,layer){Blocked=true;}
const CNavBlockedQuadTreeNode& CNavBlockedQuadTreeNode::operator=(const CNavBlockedQuadTreeNode& b){
 Position=b.Position;QuadTreeLevel=b.QuadTreeLevel;NavLayer=b.NavLayer;return *this;
}
struct Cell: CNavBlockedQuadTreeNode {
 Cell():CNavBlockedQuadTreeNode(0,0){}
 void set(int i,bool blocked,float y=0){Position=C2DVector((float)i,y);Blocked=blocked;}
 bool switchable;virtual bool IsSwitchable()const{return switchable;}
};
static Cell cells[7];
static float distanceToLine[7], along[7],radius,extension;
static bool within[7],leftSide[7]; static int links[7][7],degree[7],radiusCalls,forwardCalls,lookups,worldCalls;
static bool logged,reversePath;static int startId,endId;
static const float epsilon=.0001f;
static void nearFloat(float a,float b){assert(fabs(a-b)<epsilon);}
C2DVector& C2DVector::Normalise(){float length=(float)sqrt(X*X+Y*Y);if(length){X/=length;Y/=length;}return *this;}
float CANavQuadTreeNode::GetSize()const{return 2.f;}
C2DBoxF CANavQuadTreeNode::GetAreaCovering()const{return C2DBoxF(Position.X,Position.Y,Position.X+1,Position.Y+1);}
float C2DLineF::GetDist(const C2DBoxF& b,float* x,float* y,bool* onLeft)const{
 int i=(int)b.TLX;assert(i>=0&&i<7);*x=along[i];*y=0;*onLeft=leftSide[i];return distanceToLine[i];}
#ifndef FABLE_WIDTH_LINK_GEOMETRY
bool C2DLineF::IsWithinDist(const C2DVector& p,float extent){assert(extent>=0);return within[(int)p.X];}
#endif
const CANavQuadTreeNode* CNavigatorManager::GetNodeAt(const C2DVector& p,unsigned char layer)const{
 int id=lookups==0?startId:endId;assert(lookups<2);
 if(lookups++==0){assert(layer==3);nearFloat(p.X,reversePath?10+radius:-radius);}
 else{assert(layer==4);nearFloat(p.X,reversePath?-radius*extension:10+radius*extension);}
 nearFloat(p.Y,0);return id<0?0:&cells[id];}
void CNavigatorManager::OutputWorld(const C2DVector& p,unsigned char l){++worldCalls;assert(l==3);nearFloat(p.X,reversePath?10.f:0.f);}
const CANavQuadTreeNode* CNavigatorManager::GetNextNeighbour(const CANavQuadTreeNode& node,const CANavQuadTreeNode* prev,const C2DVector& first,bool* stop){
 assert(!stop);int n=(int)node.GetPosition().X;int at=0;
 if(prev){assert(degree[n]);nearFloat(first.X,(float)links[n][0]);while(at<degree[n]&&links[n][at]!=(int)prev->GetPosition().X)++at;assert(at<degree[n]);++at;}
 return at<degree[n]?&cells[links[n][at]]:0;}
namespace std {
// This external STLport boundary maintains the ordered binary tree. The leaf only removes its minimum.
template<> void _Rb_global<bool>::_Rebalance(_Rb_tree_node_base* p,_Rb_tree_node_base*&){p->_M_color=false;}
template<> _Rb_tree_node_base* _Rb_global<bool>::_Rebalance_for_erase(_Rb_tree_node_base* n,_Rb_tree_node_base*& root,_Rb_tree_node_base*& lowest,_Rb_tree_node_base*& highest){
 assert(n==lowest&&!n->_M_left);_Rb_tree_node_base* p=n->_M_parent;_Rb_tree_node_base* child=n->_M_right;
 if(root==n)root=child;else {assert(p->_M_left==n);p->_M_left=child;}if(child)child->_M_parent=p;
 lowest=child?child:p;while(child&&lowest->_M_left)lowest=lowest->_M_left;
 if(highest==n)highest=p;return n;}
}
class WidthInterface:public CNavigatorExternalInterface{public:
bool IsMovementBlockedAt(const C3DVector&,const C3DVector&,bool&,bool&) const{abort();}
float GetTerrainDesirabilityAt(const C3DVector&) const{abort();}
float GetTerrainHeightAt(const C3DVector&) const{abort();}
float GetThemeHeightAt(const C3DVector&) const{abort();}
float FindPosZAt(const C3DVector&,bool) const{abort();}
float FindPosZAtIncludingThemes(const C3DVector&,bool) const{abort();}
float PeekNavigatorRadius(bool physical) const{assert(!physical);++radiusCalls;return radius;}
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
float GetMinPathCost() const{abort();}
float GetMaxPathCost() const{abort();}
bool IsPlayer() const{abort();}
bool IsDead() const{abort();}
float GetForwardNavigationWidthExtension() const{++forwardCalls;return extension;}
CNavigatorExternalInterface* Clone() const{abort();}
};
class CNavRouteFixture:public CNavigatorAStar {
public:
    CNavRouteFixture(CNavigatorManager& manager,const CNavigatorExternalInterface& iface,CSteeringAgent& steering)
        : CNavigatorAStar(manager,iface) { SteeringAgent=&steering; }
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
CNavigatorExternalInterface::~CNavigatorExternalInterface(){}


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

CNavigatorAStar::CNavigatorAStar(CNavigatorManager& m,const CNavigatorExternalInterface& i):CNavigatorBase(m,0,i),BlockedStartNode(0,0),BlockedEndNode(0,0),BlockedNodeAskedToGetTo(0,0){}
void CNavigatorAStar::UpdateLastPosition(const C3DVector&){abort();}
CSteeringAgent::CSteeringAgent(const CNavigatorExternalInterface* iface,bool dummy) : NavigatorInterface(iface), DummyObstacle(dummy) {}
static unsigned state;
static unsigned draw(){state=state*1664525u+1013904223u;return state>>12;}
static bool inRange(int cell,float left,float right) {
#ifdef FABLE_WIDTH_LINK_GEOMETRY
 const float x1=reversePath?10+radius:-radius;
 const float x2=reversePath?-radius*extension:10+radius*extension;
 const C2DVector& point=cells[cell].GetPosition();
 const float dx=2*point.X-x1-x2,dy=2*point.Y;
 const float extent=left>right?left:right;
 return dx*dx+dy*dy < (x1-x2)*(x1-x2)+4*extent*extent;
#else
 return within[cell];
#endif
}
static void reference(float& l,float& r,bool clamp){
 if(startId<0||endId<0||!cells[startId].IsNavigable()||!cells[endId].IsNavigable()){l=r=0;return;}
 l=r=10*radius;bool seen[7]={false};int pending[7],count=1;pending[0]=startId;
 while(count){int at=0;for(int i=1;i<count;++i)if(distanceToLine[pending[i]]<distanceToLine[pending[at]])at=i;
  int n=pending[at];for(int j=at+1;j<count;++j)pending[j-1]=pending[j];--count;if(distanceToLine[n]>l&&distanceToLine[n]>r)break;
  seen[n]=true;
  for(int k=0;k<degree[n];++k){int v=links[n][k];if(seen[v])continue;bool scheduled=false;
   for(int j=0;j<count;++j)if(pending[j]==v)scheduled=true;if(scheduled)continue;
   float& bound=leftSide[v]?l:r;
   if(inRange(v,l,r)&&along[v]==0&&distanceToLine[v]<bound){
    if(cells[v].IsNavigable()){assert(count<7);pending[count++]=v;continue;}bound=distanceToLine[v];
   }
   seen[v]=true;
  }
 }
 if(clamp){float min=radius*1.1f;if(l<min)l=min;if(r<min)r=min;}
}
typedef std::multimap<float,const CANavQuadTreeNode*> NavQueue;
typedef NavQueue::iterator QueueIterator;
typedef value_equals<float,const CANavQuadTreeNode*> NodePredicate;
namespace std {
template<> QueueIterator FABLE_FASTCALL __find_if(QueueIterator,QueueIterator,NodePredicate,const input_iterator_tag&);
}
static void test_find_if() {
 unsigned cases=0;
 for (int count=0;count<=7;++count) {
  NavQueue queue;
  for (int key=count-1;key>=0;--key) {
   const CANavQuadTreeNode* target=&cells[key%3];
   queue.insert(std::make_pair((float)key,target));
  }
  QueueIterator index[8];
  QueueIterator pos=queue.begin();
  for(int i=0;i<count;++i,++pos) {
   assert(pos!=queue.end() && pos->first==(float)i);
   index[i]=pos;
  }
  index[count]=pos;
  assert(pos==queue.end());
  for(int first=0;first<=count;++first) for(int last=first;last<=count;++last) {
   for(int target=0;target<=3;++target) {
    int expected=first;
    while(expected<last && expected%3!=target) ++expected;
    QueueIterator got=std::__find_if(index[first],index[last],NodePredicate(&cells[target]),std::input_iterator_tag());
    assert(got==index[expected]);++cases;
   }
  }
 }
 assert(cases==480);
 puts("00a21730_TEST PASS (480 iterator ranges and targets)");
}

int main(int argc,char** argv){
 test_find_if();
 WidthInterface iface;
 CNavigatorManager mgr;
 CSteeringAgent steering(&iface,false);
 CNavRouteFixture nav(mgr,iface,steering);
 bool* output_world=argc==2?reinterpret_cast<bool*>(strtoul(argv[1],0,16)):0;
 for(int s=0;s<2056;++s){state=s+1;radius=.5f*(1+(s%4));extension=.5f*(s%5);reversePath=(s&1)!=0;
  bool accept=(s&2)!=0;startId=s==0?-1:0;endId=s==1?-1:6;
  for(int i=0;i<7;++i){bool blocked=(i!=0&&i!=6)?draw()%2!=0:(s==2&&i==0)||(s==3&&i==6);
#ifdef FABLE_WIDTH_LINK_GEOMETRY
   cells[i].set(i,blocked,float((i*11+s)%41-20));
#else
   cells[i].set(i,blocked);
#endif
   cells[i].switchable=draw()%2!=0;distanceToLine[i]=.25f*(draw()%97);
   along[i]=draw()%5?0:.5f;leftSide[i]=draw()%2!=0;within[i]=draw()%4!=0;degree[i]=0;
   for(int j=0;j<7;++j)if(draw()%3)links[i][degree[i]++]=j;
  }
  if(s%4==0)distanceToLine[0]=0;
  float wantedL,wantedR,l=-1,r=-1;reference(wantedL,wantedR,!accept);
  lookups=radiusCalls=forwardCalls=worldCalls=0;
  logged=output_world && (s&1);
  if(output_world)*output_world=logged;

  CNavWayPoint a(C2DVector(reversePath?10.f:0.f,0),3,false),b(C2DVector(reversePath?0.f:10.f,0),4,false);
  nav.CalculateNavigableWidthOfLine(a,b,l,r,accept);
  nearFloat(l,wantedL);nearFloat(r,wantedR);assert(lookups==2&&forwardCalls==1&&worldCalls==(logged?1:0));
  assert(radiusCalls==(s<4?1:4));
 }
 puts("00a1d6e0_TEST PASS");return 0;
}
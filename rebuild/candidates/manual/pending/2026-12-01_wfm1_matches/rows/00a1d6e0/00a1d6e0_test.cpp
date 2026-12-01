// Leaf: ?CalculateNavigableWidthOfLine@CNavigatorAStar@@QAEXABVCNavWayPoint@@0AAM1_N@Z
// Flags: /Gr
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
#include "engine/CNavigatorBase.h"

#include "engine/CNavigatorAStar.h"
#include "engine/GFDebugPDynamicCast.h"
#include "engine/value_equals.h"
#include "stlport/fable_algorithm.h"

#ifndef FABLE_WIDTH_LINK_PRODUCTION
static bool fixture_output_world;
void CNavigatorAStar::CalculateNavigableWidthOfLine(const CNavWayPoint& start, const CNavWayPoint& end,
    float& best_dist_left, float& best_dist_right, bool accept_blockage)
{
    if (fixture_output_world)
        NavigationManager.OutputWorld(start.Position, start.NavLayer);
    float radius = PInterface->PeekNavigatorRadius(false);
    C2DVector vector = end.Position - start.Position;
    vector.Normalise();
    C2DVector start_pos = start.Position - vector * radius;
    C2DVector end_pos = end.Position + (vector * radius) * PInterface->GetForwardNavigationWidthExtension();
    typedef std::multimap<float, const CANavQuadTreeNode*> OpenList;
    OpenList open_list;
    std::vector<C2DVector> closed_list;
    CNavBlockedQuadTreeNode blocked_node(0, 0);
    const CANavQuadTreeNode* start_node = NavigationManager.GetNodeAt(start_pos, start.NavLayer);
    const CANavQuadTreeNode* end_node = NavigationManager.GetNodeAt(end_pos, end.NavLayer);
    if (!start_node || !end_node || !start_node->IsNavigable() || !end_node->IsNavigable()) {
        best_dist_left = 0.0f;
        best_dist_right = 0.0f;
        return;
    }
    C2DLineF line(start_pos, end_pos);
    float x, y;
    bool on_left;
    float dist = line.GetDist(start_node->GetAreaCovering(), &x, &y, &on_left);
    open_list.insert(std::pair<float, const CANavQuadTreeNode*>(dist, start_node));
    best_dist_left = SteeringAgent->GetMaxDist();
    best_dist_right = SteeringAgent->GetMaxDist();
    float min_width = SteeringAgent->GetRadius(false) * 1.1f;
    while (open_list.size()) {
        OpenList::iterator first_element = open_list.begin();
        const CANavQuadTreeNode* nearest_node = first_element->second;
        dist = first_element->first;
        if (dist > best_dist_left && dist > best_dist_right) {
            if (!accept_blockage) {
                if (best_dist_left < min_width) best_dist_left = min_width;
                if (best_dist_right < min_width) best_dist_right = min_width;
            }
            return;
        }
        closed_list.push_back(nearest_node->GetPosition());
        open_list.erase(open_list.begin());
        const CANavQuadTreeNode* current_neighbour = 0;
        C2DVector first_neighbour;
        bool first_time = true;
        while ((current_neighbour = NavigationManager.GetNextNeighbour(*nearest_node, current_neighbour, first_neighbour, 0)) != 0) {
            if (first_time) {
                first_time = false;
                first_neighbour = current_neighbour->GetPosition();
            }
            if (!(current_neighbour->IsNavigable() || current_neighbour->IsSwitchable())) {
                const CNavBlockedQuadTreeNode* blocked_neighbour = GFDebugPDynamicCast(current_neighbour, (const CNavBlockedQuadTreeNode*)0);
                blocked_node = *blocked_neighbour;
                current_neighbour = &blocked_node;
            }
            if (std::find(closed_list.begin(), closed_list.end(), current_neighbour->GetPosition()) == closed_list.end() &&
                std::find_if(open_list.begin(), open_list.end(), value_equals<float, const CANavQuadTreeNode*>(current_neighbour)) == open_list.end()) {
                if (current_neighbour->IsNavigable()) {
                    if (line.IsWithinDist(current_neighbour->GetPosition(),
                        current_neighbour->GetSize() * 0.5f * (best_dist_left > best_dist_right ? best_dist_left : best_dist_right))) {
                        dist = line.GetDist(current_neighbour->GetAreaCovering(), &x, &y, &on_left);
                        if (x == 0.0f && ((on_left && dist < best_dist_left) || (!on_left && dist < best_dist_right))) {
                            open_list.insert(std::pair<float, const CANavQuadTreeNode*>(dist, current_neighbour));
                            continue;
                        }
                    }
                    closed_list.push_back(current_neighbour->GetPosition());
                } else {
                    closed_list.push_back(current_neighbour->GetPosition());
                    if (line.IsWithinDist(current_neighbour->GetPosition(),
                        current_neighbour->GetSize() * 0.5f * (best_dist_left > best_dist_right ? best_dist_left : best_dist_right))) {
                        dist = line.GetDist(current_neighbour->GetAreaCovering(), &x, &y, &on_left);
                        if (x == 0.0f) {
                            if (on_left) {
                                if (dist < best_dist_left) best_dist_left = dist;
                            } else if (dist < best_dist_right) {
                                best_dist_right = dist;
                            }
                        }
                    }
                }
            }
        }
    }
    if (!accept_blockage) {
        if (best_dist_left < min_width) best_dist_left = min_width;
        if (best_dist_right < min_width) best_dist_right = min_width;
    }
}
#endif
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <stdlib.h>
const float DELTA_NOTIONAL_ZERO=.001f;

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
 void set(int i,bool blocked){Position=C2DVector((float)i,0);Blocked=blocked;}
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
bool C2DLineF::IsWithinDist(const C2DVector& p,float extent){assert(extent>=0);return within[(int)p.X];}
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
struct Interface {
 virtual void slot0() {}
 virtual void slot1() {}
 virtual void slot2() {}
 virtual void slot3() {}
 virtual void slot4() {}
 virtual void slot5() {}
 virtual float Radius(bool physical)const{assert(!physical);++radiusCalls;return radius;}
 virtual void slot7() {}
 virtual void slot8() {}
 virtual void slot9() {}
 virtual void slot10() {}
 virtual void slot11() {}
 virtual void slot12() {}
 virtual void slot13() {}
 virtual void slot14() {}
 virtual void slot15() {}
 virtual void slot16() {}
 virtual void slot17() {}
 virtual void slot18() {}
 virtual void slot19() {}
 virtual void slot20() {}
 virtual void slot21() {}
 virtual float Extension()const{++forwardCalls;return extension;}
};
static unsigned state;
static unsigned draw(){state=state*1664525u+1013904223u;return state>>12;}
static void reference(float& l,float& r,bool clamp){
 if(startId<0||endId<0||!cells[startId].IsNavigable()||!cells[endId].IsNavigable()){l=r=0;return;}
 l=r=10*radius;bool seen[7]={false};int pending[7],count=1;pending[0]=startId;
 while(count){int at=0;for(int i=1;i<count;++i)if(distanceToLine[pending[i]]<distanceToLine[pending[at]])at=i;
  int n=pending[at];for(int j=at+1;j<count;++j)pending[j-1]=pending[j];--count;if(distanceToLine[n]>l&&distanceToLine[n]>r)break;
  seen[n]=true;
  for(int k=0;k<degree[n];++k){int v=links[n][k];if(seen[v])continue;bool scheduled=false;
   for(int j=0;j<count;++j)if(pending[j]==v)scheduled=true;if(scheduled)continue;
   float& bound=leftSide[v]?l:r;
   if(within[v]&&along[v]==0&&distanceToLine[v]<bound){
    if(cells[v].IsNavigable()){assert(count<7);pending[count++]=v;continue;}bound=distanceToLine[v];
   }
   seen[v]=true;
  }
 }
 if(clamp){float min=radius*1.1f;if(l<min)l=min;if(r<min)r=min;}
}
int main(){
 Interface iface;CNavigatorManager mgr;CNavigatorManager* pm=&mgr;Interface* pi=&iface;
 unsigned long navStore[(sizeof(CNavigatorAStar)+3)/4]={0},steerStore[64]={0};void* steer=steerStore;
 memcpy((char*)navStore+0x14,&pi,4);memcpy((char*)navStore+0x1c,&pm,4);memcpy((char*)navStore+0x20,&steer,4);memcpy(steerStore,&pi,4);
 CNavigatorAStar& nav=*reinterpret_cast<CNavigatorAStar*>(navStore);
 for(int s=0;s<2056;++s){state=s+1;radius=.5f*(1+(s%4));extension=.5f*(s%5);reversePath=(s&1)!=0;
  bool accept=(s&2)!=0;startId=s==0?-1:0;endId=s==1?-1:6;
  for(int i=0;i<7;++i){bool blocked=(i!=0&&i!=6)?draw()%2!=0:(s==2&&i==0)||(s==3&&i==6);
   cells[i].set(i,blocked);cells[i].switchable=draw()%2!=0;distanceToLine[i]=.25f*(draw()%97);
   along[i]=draw()%5?0:.5f;leftSide[i]=draw()%2!=0;within[i]=draw()%4!=0;degree[i]=0;
   for(int j=0;j<7;++j)if(draw()%3)links[i][degree[i]++]=j;
  }
  if(s%4==0)distanceToLine[0]=0;
  float wantedL,wantedR,l=-1,r=-1;reference(wantedL,wantedR,!accept);
  lookups=radiusCalls=forwardCalls=worldCalls=0;
#ifdef FABLE_WIDTH_LINK_PRODUCTION
  logged=false;
#else
  fixture_output_world = (s & 1) != 0;
  logged = fixture_output_world;
#endif
  CNavWayPoint a(C2DVector(reversePath?10.f:0.f,0),3,false),b(C2DVector(reversePath?0.f:10.f,0),4,false);
  nav.CalculateNavigableWidthOfLine(a,b,l,r,accept);
  nearFloat(l,wantedL);nearFloat(r,wantedR);assert(lookups==2&&forwardCalls==1&&worldCalls==(logged?1:0));
  assert(radiusCalls==(s<4?1:4));
 }
 puts("00a1d6e0_TEST PASS");return 0;
}

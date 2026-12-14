#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#define FABLE_RETAIL_CANAVQUADTREENODE_GETSIZE_OUTOFLINE
#define FABLE_RETAIL_CANAVQUADTREENODE_AREA_OUTOFLINE
#define FABLE_RETAIL_CNAVQUADTREE_SMALLESTNODESIZE
#define FABLE_RETAIL_CNAVQUADTREE_SETBLOCKEDNODE
#define FABLE_RETAIL_CNAVIGATORMANAGER
#define FABLE_RETAIL_NAV_WIDTH_PASS30
#define FABLE_RETAIL_CNAVIGATORMANAGER_GETNODEAT
#define FABLE_RETAIL_CANAVQUADTREENODE_ISNAVIGABLE
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE_COPY
#define FABLE_RETAIL_NAV_QUAD_TREE_BLOCKED_NODE_ACCESS_PASS32
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_NAVQUADTREE_BUILD_LANDED_LEVEL_SIZES
#define FABLE_RETAIL_CNAVQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREENODE_GETLEAF_PASS26
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CNAVQUADTREENODE_RTTI_DECLS
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_GENERATOR_CTOR
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_CNAVSWITCHABLELEAFNODE
#define FABLE_RETAIL_CNAVSWITCHABLELEAFNODE_GENERATOR_CTOR
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_CNAVQUADTREE_GETBLOCKEDNODE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CNavQuadTree.h"
#include "engine/CNavQuadTreeNode.h"
#include "engine/CNavBlockedQuadTreeNode.h"
#include "engine/CNavigatorManager.h"

inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CBaseClassNonCopyable::CBaseClassNonCopyable() {}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
inline const CSmallVector<const CANavQuadTreeNode*, 8>* CANavQuadTreeNode::GetNeighbours() const { abort(); }
inline CSmallVector<const CANavQuadTreeNode*, 8>* CANavQuadTreeNode::GetNeighbours() { abort(); }
inline bool CANavQuadTreeNode::IsNeighbourOf(const CANavQuadTreeNode*) const { abort(); }
inline const CNavRegion* CANavQuadTreeNode::GetRegion() const { abort(); }
inline unsigned char CANavQuadTreeNode::GetPreferabilityCost() const { abort(); }
inline bool CANavQuadTreeNode::IsSwitchable() const { abort(); }
inline bool CANavQuadTreeNode::IsSwitchableOn(unsigned __int64) const { abort(); }
inline void CANavQuadTreeNode::SetUpNeighboursWithLeaf(enum ENavQuadTreeNeighbours, CANavQuadTreeNode*) { abort(); }
inline void CANavQuadTreeNode::SetUpNeighbours(enum ENavQuadTreeNeighbours, CANavQuadTreeNode*) { abort(); }
inline void CANavQuadTreeNode::CalculateChildrenNeighbours() { abort(); }
inline void CANavQuadTreeNode::RemoveNeighbours() { abort(); }
inline bool CNavBlockedQuadTreeNode::HasNeighbours() const { abort(); }
inline long CNavBlockedQuadTreeNode::GetRegionID() const { return 0; }
inline ENavQuadTreeNodeType CNavBlockedQuadTreeNode::GetNodeType() const { return NAV_NODE_BLOCKED; }
inline const CANavQuadTreeNode* CNavBlockedQuadTreeNode::GetLeafNodeAt(const C2DVector&) const { abort(); }
inline bool CNavBlockedQuadTreeNode::MakeRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&) { abort(); }
inline bool CNavBlockedQuadTreeNode::AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&) { abort(); }
inline bool CNavBlockedQuadTreeNode::RemoveRegionZero() { abort(); }
inline unsigned long CNavBlockedQuadTreeNode::GetMemoryUsage(unsigned long&, unsigned long&, unsigned long&, unsigned long&) const { abort(); }
inline void CNavBlockedQuadTreeNode::AddToIndexTable(long&, std::map<const CANavQuadTreeNode*, long>&) const { abort(); }
inline void CNavBlockedQuadTreeNode::SaveToFile(CAFile&, const std::map<const CANavQuadTreeNode*, long>&, bool, const C2DVector&) const { abort(); }
inline void CNavBlockedQuadTreeNode::ConvertIndexesToPointers(const std::map<long, CANavQuadTreeNode*>&) { abort(); }
inline CNavBlockedQuadTreeNode::CNavBlockedQuadTreeNode(unsigned char level, unsigned char layer)
    : CANavQuadTreeNode(C2DVector(-1.0f, -1.0f), level, layer)
{
    Blocked = true;
}



#ifndef NAV_TEST_STARTUP
CNavBlockedQuadTreeNode CNavQuadTree::BlockedNode(0,0);
#endif

namespace {
C2DVector query;
unsigned char asked;
const CANavQuadTreeNode* hit;
int queries;
}
inline const CANavQuadTreeNode* CNavigatorManager::GetNodeAt(const C2DVector& p,unsigned char layer) const {
    query=p;asked=layer;++queries;return hit;
}
#ifdef NAV_TEST_SIZES
const float g_QuadTreeLevelSizes[]={32,16,8,4,2,1,0.5f};
#else
inline float CANavQuadTreeNode::GetSize() const {return 32.0f/(1<<QuadTreeLevel);}
inline float __fastcall CNavQuadTree::GetSmallestNodeSize(){return 0.5f;}
#endif
#ifndef NAV_TEST_SET
inline void __fastcall CNavQuadTree::SetBlockedNode(float x,float y,long layer,long level){
    BlockedNode.Position=C2DVector(x,y);BlockedNode.NavLayer=(unsigned char)layer;BlockedNode.QuadTreeLevel=(unsigned char)level;
}
#endif

#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_CNAVIGATORBASE_ORIGINAL_ACCESS
#include "engine/CNavigatorBase.h"
#include "engine/C3DVector.h"
enum ENavigatorReturn { UnusedReturn };
class CNavigatorExternalInterface {};
extern const float DELTA_NOTIONAL_ZERO=0.0001f;
inline CBaseObject::CBaseObject(){}
inline CBaseObject::~CBaseObject(){}
inline void CBaseObject::Validate()const{}
inline void CClass::Save(CCharString&){}
inline CNavigatorBase::CNavigatorBase(CNavigatorManager& mgr,unsigned long,const CNavigatorExternalInterface&):NavigationManager(mgr){}
inline CNavigatorBase::~CNavigatorBase(){}
inline void CNavigatorBase::CreateLineList(std::vector<C3DVector>&){abort();}
inline void CNavigatorBase::Interrupt(){abort();}
inline void CNavigatorBase::CalculateNavigableWidthOfLine(const C3DVector&,const C3DVector&,float&,float&){abort();}
struct Walker : CNavigatorBase {
    Walker(CNavigatorManager& m,const CNavigatorExternalInterface& ext):CNavigatorBase(m,0,ext){}
    virtual ENavigatorReturn MoveToPos(const C3DVector&, const C3DVector&, float, C3DVector&, bool, bool, bool, bool, bool, bool, float) { abort(); }
    virtual ENavigatorReturn MoveToPosProximity(const C3DVector&, const C3DVector&, float, float, C3DVector&, bool, bool, bool, bool, bool, bool, float) { abort(); }
    virtual ENavigatorReturn MoveToNavLineOfSightProximity(const C3DVector&, const C3DVector&, float, float, C3DVector&, bool, bool, bool, bool, bool, bool, float) { abort(); }
    virtual C3DVector GetRandomNavigablePos(const C3DVector&, float, bool) const { abort(); }
    virtual C3DVector GetRandomNavigablePos(const C3DVector&, float, const C2DVector&, float) const { abort(); }
    virtual bool GetNearestNavigablePosTo(const C3DVector&, float, C3DVector&) const { abort(); }
    virtual bool CanNavigateToPos(const C3DVector&, const C3DVector&, float, bool) const { abort(); }
    virtual bool IsNavLineOfSightClear(const C3DVector&, const C3DVector&) const { abort(); }
    virtual bool IsNewDestinationGoingToCauseRestart(const C3DVector&, float) const { abort(); }
    virtual const C3DVector& GetCurrentDestination() const { abort(); }
    virtual void UpdateLastPosition(const C3DVector&) { abort(); }
    virtual void CalculateRouteFromTo(const C3DVector&, const C3DVector&, std::vector<std::pair<C2DVector, unsigned char>, std::allocator<std::pair<C2DVector, unsigned char> > >&) { abort(); }
    virtual void InitialiseFromPreCalculatedRoute(const C3DVector&, const std::vector<std::pair<C2DVector, unsigned char>, std::allocator<std::pair<C2DVector, unsigned char> > >&, const C3DVector&) { abort(); }
};

int main(){
    CNavigatorManager m;
    CNavigatorExternalInterface ext; Walker walker(m,ext); CNavigatorBase& subject=walker;
    CNavBlockedQuadTreeNode* shared=CNavQuadTree::GetBlockedNode();
    CNavBlockedQuadTreeNode center(0,0),last(6,0),answer(1,0);
    assert(center.GetSize()==32.0f && CNavQuadTree::GetSmallestNodeSize()==0.5f);
    CNavQuadTree::SetBlockedNode(2,3,4,5);assert(shared->NavLayer==4);
    assert(m.GetNodeAt(C2DVector(0,0),0)==0);
    const float probes[][4]={
        {0,0,-3.75f,4.25f}, {0,4.25f,0.5f,4.25f}, {4.25f,4.25f,4.25f,3.75f},
        {4.25f,0,4.25f,-0.5f}, {4.25f,-4.25f,3.75f,-4.25f}, {0,-4.25f,-0.5f,-4.25f},
        {-4.25f,-4.25f,-4.25f,-3.75f}, {-4.25f,0,-4.25f,0.5f}, {-4.25f,4.25f,-3.75f,4.25f},
        {1,1,1,1}
    };
    for(int i=0;i<10240;++i){
        int row=i%10;
        float x=float(i%73)-36,y=float(i%57)-28;
        center.Position=C2DVector(x,y);center.QuadTreeLevel=2;center.NavLayer=(unsigned char)(i*97);
        last.Position=C2DVector(x+probes[row][0],y+probes[row][1]);
        C2DVector target(x+probes[row][2],y+probes[row][3]);
        const CANavQuadTreeNode* prev=row==0?0:&last;
        answer.Position=target;
        hit=(i/10)%2?&answer:0;
        C2DVector start=target;
        if((i/20)%2)start.Y+=0.125f;
        else if(i&1)start.X+=0.00005f;
        bool missing=hit!=0;
        bool* flag=(i/40)%2?&missing:0;
        queries=0;
        const CANavQuadTreeNode* got=subject.GetNextNeighbour(center,prev,start);
        assert(queries==1 && asked==center.NavLayer && query.X==target.X && query.Y==target.Y);
        if(prev && (i/20)%2==0)assert(!got);else assert(got==(hit?hit:shared));
        if(!hit)assert(shared->Position.X==target.X && shared->Position.Y==target.Y && shared->NavLayer==asked && shared->QuadTreeLevel==6);
        
    }
    printf("00a472f0_TEST PASS 10240 cases\n");
    return 0;
}

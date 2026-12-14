#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#define FABLE_RETAIL_CANAVQUADTREENODE_FRIENDNODE
#define FABLE_RETAIL_NAV_QUAD_TREE_BLOCKED_NODE_ACCESS_PASS32
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_NAVQUADTREE_BUILD_LANDED_LEVEL_SIZES
#define FABLE_RETAIL_CNAVQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREENODE_GETLEAF_PASS26
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CNAVQUADTREENODE_RTTI_DECLS
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_GENERATOR_CTOR
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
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
inline ENavQuadTreeNodeType CNavBlockedQuadTreeNode::GetNodeType() const { return NAV_QUAD_TREE_BLOCKED_NODE; }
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
int dead, order[32], calls;
struct Child : CNavBlockedQuadTreeNode {
    int id, kind;
    Child(int tag,int state):CNavBlockedQuadTreeNode(1,2),id(tag),kind(state) { LeafNode=state<3; }
    virtual ~Child() { order[dead++]=id; }
    virtual long GetRegionID() const { return kind==1 ? 27 : 0; }
    virtual ENavQuadTreeNodeType GetNodeType() const {
        return kind>=3 ? NAV_QUAD_TREE_NON_LEAF_NODE : kind==2 ? NAV_QUAD_TREE_SWITCHABLE_NODE : NAV_QUAD_TREE_NAVIGABLE_NODE;
    }
    virtual bool RemoveRegionZero() { ++calls;return kind==3; }
};
}

class CAFile {};
inline CNavQuadTreeNode::CNavQuadTreeNode(const C2DVector& pos,unsigned char level,unsigned char layer,CAFile&)
    :CANavQuadTreeNode(pos,level,layer),TLNode(0),TRNode(0),BLNode(0),BRNode(0) { LeafNode=false; }
inline bool CNavQuadTreeNode::HasNeighbours() const { abort(); }
inline long CNavQuadTreeNode::GetRegionID() const { abort(); }
inline ENavQuadTreeNodeType CNavQuadTreeNode::GetNodeType() const { return NAV_QUAD_TREE_NON_LEAF_NODE; }
#ifndef NAV_TEST_LEAF
inline const CANavQuadTreeNode* CNavQuadTreeNode::GetLeafNodeAt(const C2DVector&) const { abort(); }
#else
const float g_QuadTreeLevelSizes[]={32,16,8,4,2,1,0.5f};
#endif
inline bool CNavQuadTreeNode::MakeRegion(const CNavRegion*,std::list<CANavQuadTreeNode*>&){abort();}
inline bool CNavQuadTreeNode::AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion*,std::list<CANavQuadTreeNode*>&){abort();}
inline unsigned long CNavQuadTreeNode::GetMemoryUsage(unsigned long&,unsigned long&,unsigned long&,unsigned long&) const{abort();}
inline void CNavQuadTreeNode::SetUpNeighboursWithLeaf(ENavQuadTreeNeighbours,CANavQuadTreeNode*){abort();}
inline void CNavQuadTreeNode::SetUpNeighbours(ENavQuadTreeNeighbours,CANavQuadTreeNode*){abort();}
inline void CNavQuadTreeNode::CalculateChildrenNeighbours(){abort();}
inline void CNavQuadTreeNode::RemoveNeighbours(){abort();}
inline void CNavQuadTreeNode::AddToIndexTable(long&,std::map<const CANavQuadTreeNode*,long>&)const{abort();}
inline void CNavQuadTreeNode::SaveToFile(CAFile&,const std::map<const CANavQuadTreeNode*,long>&,bool,const C2DVector&)const{abort();}
inline void CNavQuadTreeNode::ConvertIndexesToPointers(const std::map<long,CANavQuadTreeNode*>&){abort();}
struct Branch : CNavQuadTreeNode {
    Branch(CAFile& f):CNavQuadTreeNode(C2DVector(0,0),0,0,f){}
    using CNavQuadTreeNode::SetTLNode;
    using CNavQuadTreeNode::SetTRNode;
    using CNavQuadTreeNode::SetBLNode;
    using CNavQuadTreeNode::SetBRNode;
    using CNavQuadTreeNode::RemoveRegionZero;
};
#ifndef NAV_TEST_DESTRUCTOR
inline CNavQuadTreeNode::~CNavQuadTreeNode() {}
#endif
#ifndef NAV_TEST_SETTERS
inline void CNavQuadTreeNode::SetTLNode(CANavQuadTreeNode* n){ delete TLNode; TLNode=n; }
inline void CNavQuadTreeNode::SetTRNode(CANavQuadTreeNode* n){ delete TRNode; TRNode=n; }
inline void CNavQuadTreeNode::SetBLNode(CANavQuadTreeNode* n){ delete BLNode; BLNode=n; }
inline void CNavQuadTreeNode::SetBRNode(CANavQuadTreeNode* n){ delete BRNode; BRNode=n; }
#endif
int main(){
    CNavBlockedQuadTreeNode* blocked=CNavQuadTree::GetBlockedNode();
    CAFile f;
    {Branch smoke(f); smoke.SetTLNode(0); smoke.SetTRNode(0); smoke.SetBLNode(0); smoke.SetBRNode(0);}
    for(int i=0;i<1296;++i){
        dead=calls=0;
        Branch t(f);
        CANavQuadTreeNode** fields[]={&t.TLNode,&t.TRNode,&t.BLNode,&t.BRNode};
        CANavQuadTreeNode* expected[4];int n=0,recurse=0,k=i,kept=0;
        for(int j=0;j<4;++j,k/=6){
            int v=k%6;
            *fields[j]=v==5 ? static_cast<CANavQuadTreeNode*>(blocked) : new Child(j,v);
            bool erase=v==0 || v==3;
            n+=erase;recurse+=v==3 || v==4;
            expected[j]=erase?blocked:*fields[j];kept+=expected[j]!=blocked;
        }
        bool result=t.RemoveRegionZero();
        assert(result==(kept==0) && dead==n && calls==recurse);
        for(int j=0;j<4;++j){
            assert(*fields[j]==expected[j]);
            if(expected[j]!=blocked)delete expected[j];
            *fields[j]=0;
        }
    }
    printf("00a76060_TEST PASS 1296 cases\n");
    return 0;
}

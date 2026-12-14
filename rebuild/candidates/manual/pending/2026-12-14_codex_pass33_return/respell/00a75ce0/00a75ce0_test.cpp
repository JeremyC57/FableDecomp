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
inline const CANavQuadTreeNode* CNavQuadTreeNode::GetLeafNodeAt(const C2DVector&) const { abort(); }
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
#ifndef NAV_TEST_REGION
inline bool CNavQuadTreeNode::RemoveRegionZero(){abort();}
#endif
int main(){
    CNavBlockedQuadTreeNode* blocked=CNavQuadTree::GetBlockedNode();
    CAFile f;
    for(int i=0;i<1296;++i){
        dead=calls=0;
        Branch t(f);
        CANavQuadTreeNode** fields[]={&t.TLNode,&t.TRNode,&t.BLNode,&t.BRNode};
        int choice=i%3;
        for(int j=0;j<4;++j)*fields[j]=blocked;
        t.TRNode=choice==1?blocked:0;
        if(choice==2)t.TRNode=new Child(i,0);
        CANavQuadTreeNode* next=(i/3)%3==0 ? blocked : 0;
        if((i/3)%3==2)next=new Child(i+1,0);
        t.SetTRNode(next);
        assert(t.TRNode==next && dead==(choice==2));
        if(dead)assert(order[0]==i);
        for(int j=0;j<4;++j)if(fields[j]!=&t.TRNode)assert(*fields[j]==blocked);
        if(next!=blocked)delete next;
        t.TRNode=0;
    }
    printf("00a75ce0_TEST PASS 1296 cases\n");
    return 0;
}

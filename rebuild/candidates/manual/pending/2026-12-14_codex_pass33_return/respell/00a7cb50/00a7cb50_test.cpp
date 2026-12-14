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
class CDeleteNavNode {
public:
    CDeleteNavNode() { }
    CDeleteNavNode(const CDeleteNavNode&) { }
    void operator()(CANavQuadTreeNode* node) const
    {
        if (node && node != CNavQuadTree::GetBlockedNode())
            delete node;
    }
};

namespace std {
template <class _InputIter, class _Function>
_Function __fastcall for_each(_InputIter __first, _InputIter __last, _Function __f);
}
int main(){
    CNavBlockedQuadTreeNode* blocked=CNavQuadTree::GetBlockedNode();
    for(int i=0;i<4096;++i){
        dead=calls=0;
        CANavQuadTreeNode* ptr[16];int count=i%17,n=0,expected[16];
        for(int j=0;j<count;++j){
            int choice=((i>>(j%10))+j)%3;
            ptr[j]=choice==1?blocked:0;
            if(choice==2){ptr[j]=new Child(j,0);expected[n++]=j;}
        }
        std::for_each(ptr,ptr+count,CDeleteNavNode());
        assert(dead==n);
        for(int j=0;j<n;++j)assert(order[j]==expected[j]);
    }
    printf("00a7cb50_TEST PASS 4096 cases\n");
    return 0;
}

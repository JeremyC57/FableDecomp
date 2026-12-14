#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#define FABLE_RETAIL_CANAVQUADTREENODE_FRIENDNODE
#define FABLE_RETAIL_CNAVQUADTREE_SETBLOCKEDNODE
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
int main(){
    CNavBlockedQuadTreeNode* blocked=CNavQuadTree::GetBlockedNode();
    for(int i=0;i<4096;++i){
        dead=calls=0;
        long x=i*287-100000,y=2200-i*812;
        CNavQuadTree::SetBlockedNode(x*0.125f,y*0.5f,x,y);
        assert(blocked->GetPosition().X==x*0.125f && blocked->GetPosition().Y==y*0.5f);
        assert(blocked->GetNavLayer()==(unsigned char)x);
        const unsigned char* bytes=reinterpret_cast<const unsigned char*>(blocked);
        assert(bytes[12]==(unsigned char)y && bytes[14]==1 && bytes[15]==1);
    }
    printf("00a76340_TEST PASS 4096 cases\n");
    return 0;
}

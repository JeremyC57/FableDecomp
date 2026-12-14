#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#define FABLE_RETAIL_CNAVQUADTREE_CLEARNODES
#define FABLE_RETAIL_CVECTORMAP_DEALLOCATEMEMORY
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_VECTOR_C
struct Access;
#define private private: friend struct ::Access; private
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
#undef private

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
int dead, order[256], calls;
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

inline CNavQuadTree::~CNavQuadTree(){}
struct Access {
    static void clear(CNavQuadTree& t){t.ClearNodes();}
};
typedef CVectorMap<long,CCountedPointer<CNavConnectorNode> > Connectors;
#ifndef NAV_TEST_CONNECTORS
template<> inline void Connectors::DeallocateMemory(){
    assert(empty());
}
#endif
int main(){
    CNavBlockedQuadTreeNode probe(0,1);
    assert(probe.GetNavLayer()==1);
    CANavQuadTreeNode* blocked=CNavQuadTree::GetBlockedNode();
    for(int i=0;i<4096;++i){
        CNavQuadTree t;dead=0;
        int count=i%6,total=0,kept[256];
        t.NavigationLayers.resize(count);
        t.ConnectorNodes.DeallocateMemory();
        for(int j=0;j<count;++j){
            CArray<CANavQuadTreeNode*>& entries=t.NavigationLayers[j].Nodes;
            int n=(i/6+7*j)%33;
            for(int k=0;k<n;++k){
                CANavQuadTreeNode* node=0;
                int v=(i+j+k)%5;
                if(v==1)node=blocked;
                if(v>=2){kept[total++]=j*100+k;node=new Child(j*100+k,0);}
                entries.push_back(node);
            }
            if((i+j)%7==0 && !n)entries.push_back(0),entries.clear();
        }
        Access::clear(t);
        assert(dead==total && t.NavigationLayers.size()==count);
        for(int j=0;j<total;++j)assert(kept[j]==order[j]);
        for(int j=0;j<count;++j){
            CArray<CANavQuadTreeNode*>& entries=t.NavigationLayers[j].Nodes;
            assert(entries.empty() && !entries.capacity());
        }
        Access::clear(t);assert(dead==total);
    }
    printf("00a792e0_TEST PASS 4096 cases\n");
    return 0;
}

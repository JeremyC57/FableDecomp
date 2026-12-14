#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#define FABLE_RETAIL_C2DVECTOR_INITIALISE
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
    virtual const CANavQuadTreeNode* GetLeafNodeAt(const C2DVector&) const { ++calls;return this; }
    virtual ~Child() { order[dead++]=id; }
    virtual long GetRegionID() const { return kind==1 ? 27 : 0; }
    virtual ENavQuadTreeNodeType GetNodeType() const {
        return kind>=3 ? NAV_QUAD_TREE_NON_LEAF_NODE : kind==2 ? NAV_QUAD_TREE_SWITCHABLE_NODE : NAV_QUAD_TREE_NAVIGABLE_NODE;
    }
    virtual bool RemoveRegionZero() { ++calls;return kind==3; }
};
}

inline CNavQuadTree::~CNavQuadTree() {}
int main(){
    CNavQuadTree t;
    CNavBlockedQuadTreeNode* shared=CNavQuadTree::GetBlockedNode();
    Child child(0,1);
    t.MapPos=C2DVector(-48,8);
    t.MapWidth=128;t.MapHeight=96;
    t.NavigationLayers.resize(3);
    for(int k=0;k<3;++k)
        for(int j=0;j<12;++j)t.NavigationLayers[k].Nodes.push_back((k+j)%3==1 ? shared : &child);
    int count=0;
    for(int mode=0;mode<4;++mode)
    for(int layer=-1;layer<4;++layer)
    for(int x=-1;x<=16;++x)
    for(int y=-1;y<=12;++y){
        t.Activated=(mode&1)!=0;t.Initialising=(mode&2)!=0;
        C2DVector pos(-48+x*8.0f+0.25f,8+y*8.0f+0.5f);
        bool active=mode!=0 && layer>=0 && layer<3 && x>=0 && x<16 && y>=0 && y<12;
        bool blocked=active && (layer+x/4+y/4*4)%3==1;
        calls=0;
        const CANavQuadTreeNode* got=t.GetNodeAt(pos,layer);
        assert(got==(active?(blocked?shared:&child):0) && calls==(active && !blocked));
        if(blocked){
            assert(got->GetPosition().X==-48+x/4*32+16 && got->GetPosition().Y==8+y/4*32+16);
            assert(got->GetNavLayer()==layer && reinterpret_cast<const unsigned char*>(got)[12]==0);
        }
        ++count;
    }
    printf("00a770b0_TEST PASS %d cases\n",count);
    return 0;
}

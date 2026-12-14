#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE_GENERATOR_CTOR
#define FABLE_RETAIL_NAV_BUILD_LEAF_VTABLE_PASS30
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
#include "engine/CNavSwitchableLeafNode.h"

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
inline bool CNavNavigableLeafNode::IsNeighbourOf(const CANavQuadTreeNode*) const { abort(); }
inline void CNavNavigableLeafNode::SetUpNeighboursWithLeaf(ENavQuadTreeNeighbours,CANavQuadTreeNode*) { abort(); }
inline void CNavNavigableLeafNode::SetUpNeighbours(ENavQuadTreeNeighbours,CANavQuadTreeNode*) { abort(); }
inline void CNavNavigableLeafNode::RemoveNeighbours() { abort(); }
inline bool CNavNavigableLeafNode::HasNeighbours() const { abort(); }
inline bool CNavSwitchableLeafNode::HasNeighbours() const { abort(); }
inline long CNavNavigableLeafNode::GetRegionID() const { abort(); }
inline long CNavSwitchableLeafNode::GetRegionID() const { abort(); }
inline ENavQuadTreeNodeType CNavNavigableLeafNode::GetNodeType() const { abort(); }
inline ENavQuadTreeNodeType CNavSwitchableLeafNode::GetNodeType() const { abort(); }
inline const CANavQuadTreeNode* CNavNavigableLeafNode::GetLeafNodeAt(const C2DVector&) const { abort(); }
inline bool CNavNavigableLeafNode::MakeRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&) { abort(); }
inline bool CNavSwitchableLeafNode::MakeRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&) { abort(); }
inline bool CNavNavigableLeafNode::AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&) { abort(); }
inline bool CNavSwitchableLeafNode::AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&) { abort(); }
inline bool CNavNavigableLeafNode::RemoveRegionZero() { abort(); }
inline bool CNavSwitchableLeafNode::RemoveRegionZero() { abort(); }
inline unsigned long CNavNavigableLeafNode::GetMemoryUsage(unsigned long&, unsigned long&, unsigned long&, unsigned long&) const { abort(); }
inline unsigned long CNavSwitchableLeafNode::GetMemoryUsage(unsigned long&, unsigned long&, unsigned long&, unsigned long&) const { abort(); }
inline void CNavNavigableLeafNode::AddToIndexTable(long&, std::map<const CANavQuadTreeNode*, long>&) const { abort(); }
inline void CNavNavigableLeafNode::SaveToFile(CAFile&, const std::map<const CANavQuadTreeNode*, long>&, bool, const C2DVector&) const { abort(); }
inline void CNavSwitchableLeafNode::SaveToFile(CAFile&, const std::map<const CANavQuadTreeNode*, long>&, bool, const C2DVector&) const { abort(); }
inline void CNavNavigableLeafNode::ConvertIndexesToPointers(const std::map<long, CANavQuadTreeNode*>&) { abort(); }

extern const float DELTA_NOTIONAL_ZERO=0.0001f;
const float g_QuadTreeLevelSizes[]={32,16,8,4,2,1,0.5f};
namespace { bool uniform,detail;int costCalls; }
inline CNavQuadTree::~CNavQuadTree(){}
#ifndef NAV_TEST_REGION
inline bool CNavQuadTreeNode::RemoveRegionZero(){abort();}
#endif
#ifndef NAV_TEST_DESTRUCTOR
inline CNavQuadTreeNode::~CNavQuadTreeNode(){
    CANavQuadTreeNode* children[]={TLNode,TRNode,BLNode,BRNode};
    for(int j=0;j<4;++j)if(children[j]!=CNavQuadTree::GetBlockedNode())delete children[j];
}
#endif
inline bool CNavQuadTreeNode::GoToHigherDetail(const std::vector<C2DBoxF>&) const {return detail;}
inline bool CNavQuadTree::IsAreaAllSamePreferability(const CANavQuadTreeNode*) const {return uniform;}
inline unsigned char CNavQuadTree::GetPreferabilityCostForNode(const CANavQuadTreeNode*)const {++costCalls;return 17;}
inline CNavSwitchableLeafNode::CNavSwitchableLeafNode(const C2DVector& p,unsigned char level,unsigned char layer,unsigned char cost,const std::vector<unsigned __int64>& ids)
    :CNavNavigableLeafNode(p,level,layer,cost){assert(!ids.empty());}
inline bool C2DLineF::IntersectsWith(const C2DBoxF&)const{abort();}
inline bool C2DBoxF::ContainsPoint(const C2DVector& p) const {return TLX<=p.X && p.X<=BRX && TLY<=p.Y && p.Y<=BRY;}
#ifndef NAV_TEST_SETTERS
inline void CNavQuadTreeNode::SetTLNode(CANavQuadTreeNode* n){ delete TLNode; TLNode=n; }
inline void CNavQuadTreeNode::SetTRNode(CANavQuadTreeNode* n){ delete TRNode; TRNode=n; }
inline void CNavQuadTreeNode::SetBLNode(CANavQuadTreeNode* n){ delete BLNode; BLNode=n; }
inline void CNavQuadTreeNode::SetBRNode(CANavQuadTreeNode* n){ delete BRNode; BRNode=n; }

#endif
struct Branch : CNavQuadTreeNode {
    Branch(CAFile& f):CNavQuadTreeNode(C2DVector(0,0),0,0,f){}
    using CNavQuadTreeNode::GoToHigherDetail;
    using CNavQuadTreeNode::SetTLNode;
    using CNavQuadTreeNode::SetTRNode;
    using CNavQuadTreeNode::SetBLNode;
    using CNavQuadTreeNode::SetBRNode;
};
class CAFile {};
inline CNavQuadTreeNode::CNavQuadTreeNode(const C2DVector& p,unsigned char level,unsigned char layer,CAFile&)
 :CANavQuadTreeNode(p,level,layer),TLNode(0),TRNode(0),BLNode(0),BRNode(0){}
template<class T> void require(T p){assert(p!=0);}
int main(){
    CNavQuadTree tree;
    CAFile f;
    Branch probe(f);
    CNavBlockedQuadTreeNode sentinel(1,2);assert(sentinel.GetNavLayer()==2);
    std::vector<unsigned __int64> keys;keys.push_back(123);
    CNavSwitchableLeafNode switchable(C2DVector(0,0),6,0,13,keys);
    assert(switchable.GetPreferabilityCost()==13);
    assert(!probe.GoToHigherDetail(tree.DetailedAreas));
    probe.SetTLNode(0);probe.SetTRNode(0);probe.SetBLNode(0);probe.SetBRNode(0);
    require(&CNavQuadTree::IsAreaAllSamePreferability);
    require(&CNavQuadTree::GetPreferabilityCostForNode);
    require<bool(C2DLineF::*)(const C2DBoxF&)const>(&C2DLineF::IntersectsWith);
    require(&C2DBoxF::ContainsPoint);
    tree.MapPos=C2DVector(0,0);tree.MapWidth=tree.MapHeight=16;
    tree.NavigationLayers.resize(2);
    tree.TopologyWeights.resize(256,0);
    for(int i=0;i<4096;++i){
        int x=2*(i%8),y=2*((i/8)%8),mask=i/64%16;
        int layer=(i/1024)%2;
        uniform=(i/2048)!=0;
        detail=false;
        for(int j=0;j<4;++j)tree.TopologyWeights[(y+j/2)*16+x+j%2]=(mask&(1<<j))?255:0;
        ENavQuadTreeNodeType kind=NAV_QUAD_TREE_NON_LEAF_NODE;
        std::vector<unsigned __int64> ids;
        costCalls=0;
        CNavQuadTreeNode root(C2DVector(x+1,y+1),4,layer,tree,kind,ids);
        bool split=(!layer && mask) || !uniform;
        assert(ids.empty() && kind==(!layer && mask==15?NAV_QUAD_TREE_BLOCKED_NODE:split?NAV_QUAD_TREE_NON_LEAF_NODE:NAV_QUAD_TREE_NAVIGABLE_NODE));
        CANavQuadTreeNode* child[]={root.TLNode,root.TRNode,root.BLNode,root.BRNode};
        int leaves=0;
        for(int j=0;j<4;++j){
            if(!split){assert(!child[j]);continue;}
            if(!layer && (mask&(1<<j))){assert(child[j]==tree.GetBlockedNode());continue;}
            ++leaves;
            assert(child[j] && child[j]!=tree.GetBlockedNode() && child[j]->GetNavLayer()==layer);
            assert(child[j]->GetPosition().X==x+j%2+0.5f && child[j]->GetPosition().Y==y+j/2+0.5f);
            assert(child[j]->GetPreferabilityCost()==17);
        }
        assert(leaves==costCalls);
    }
    printf("00a79b30_TEST PASS 4096 cases\n");return 0;
}

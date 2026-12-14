#define FABLE_RETAIL_NAV_QUAD_TREE_BLOCKED_NODE_ACCESS_PASS32
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE_REGION
#define FABLE_RETAIL_NAV_LEAF_DTOR_PASS33
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_CNAVQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREENODE_GETLEAF_PASS26
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CNAVQUADTREENODE_RTTI_DECLS
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_GENERATOR_CTOR
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_CNAVQUADTREE_GETBLOCKEDNODE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_NAV_AREA_INITIALISE_PASS30
#define FABLE_RETAIL_CNAVQUADTREE_JOINNAVIGATIONLAYERS
#define FABLE_RETAIL_CNAVQUADTREE_VERIFYTRANSITIONPOINTS
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE_GENERATOR_CTOR
#define FABLE_RETAIL_NAV_BUILD_LEAF_VTABLE_PASS30
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_LIST_ASSIGN_BODY
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_NAV_AREA_LAYER_PUSH
#define FABLE_RETAIL_NAV_AREA_LAYER_BODY
#define FABLE_RETAIL_NAV_AREA_COPY_PAIR
#define FABLE_RETAIL_NAV_AREA_PAIR_BODY
#define FABLE_RETAIL_NAV_AREA_ERASE_COPY
#define FABLE_RETAIL_NAV_AREA_POSITION_BODY
#define FABLE_RETAIL_NAV_AREA_RAW_PAIR_COPY
#define FABLE_RETAIL_NAV_AREA_PAIR_GROW
#define FABLE_RETAIL_NAV_AREA_PAIR_GROW_INLINE
#define FABLE_RETAIL_NAV_AREA_PAIR_PUSH
#define FABLE_RETAIL_NAV_AREA_PAIR_PUSH_INLINE
#define FABLE_RETAIL_NAV_AREA_FILL_NODES
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "engine/CNavQuadTree.h"
#include "engine/CNavQuadTreeNode.h"
#include "engine/CNavBlockedQuadTreeNode.h"
#include "engine/CNavNavigableLeafNode.h"
#include "engine/CNavigationAreaInit.h"

#include "engine/GFGetTime.h"
#include "fable_assert.h"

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
inline const CANavQuadTreeNode* CNavQuadTreeNode::GetLeafNodeAt(const C2DVector& pos) const { abort(); }
inline bool CNavQuadTreeNode::MakeRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&) { abort(); }
inline bool CNavQuadTreeNode::AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&) { abort(); }
inline bool CNavQuadTreeNode::RemoveRegionZero() { abort(); }
inline unsigned long CNavQuadTreeNode::GetMemoryUsage(unsigned long&, unsigned long&, unsigned long&, unsigned long&) const { abort(); }
inline void CNavQuadTreeNode::SetUpNeighboursWithLeaf(ENavQuadTreeNeighbours, CANavQuadTreeNode*) { abort(); }
inline void CNavQuadTreeNode::SetUpNeighbours(ENavQuadTreeNeighbours, CANavQuadTreeNode*) { abort(); }
inline void CNavQuadTreeNode::CalculateChildrenNeighbours() { abort(); }
inline void CNavQuadTreeNode::RemoveNeighbours() { abort(); }
inline void CNavQuadTreeNode::AddToIndexTable(long&, std::map<const CANavQuadTreeNode*, long>&) const { abort(); }
inline void CNavQuadTreeNode::SaveToFile(CAFile&, const std::map<const CANavQuadTreeNode*, long>&, bool, const C2DVector&) const { abort(); }
inline void CNavQuadTreeNode::ConvertIndexesToPointers(const std::map<long, CANavQuadTreeNode*>&) { abort(); }
inline bool CNavQuadTreeNode::HasNeighbours() const { abort(); }
inline long CNavQuadTreeNode::GetRegionID() const { abort(); }
inline ENavQuadTreeNodeType CNavQuadTreeNode::GetNodeType() const { abort(); }
inline bool CNavBlockedQuadTreeNode::HasNeighbours() const { abort(); }
inline long CNavBlockedQuadTreeNode::GetRegionID() const { abort(); }
inline ENavQuadTreeNodeType CNavBlockedQuadTreeNode::GetNodeType() const { abort(); }
inline const CANavQuadTreeNode* CNavBlockedQuadTreeNode::GetLeafNodeAt(const C2DVector&) const { abort(); }
inline bool CNavBlockedQuadTreeNode::MakeRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&) { abort(); }
inline bool CNavBlockedQuadTreeNode::AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&) { abort(); }
inline bool CNavBlockedQuadTreeNode::RemoveRegionZero() { abort(); }
inline unsigned long CNavBlockedQuadTreeNode::GetMemoryUsage(unsigned long&, unsigned long&, unsigned long&, unsigned long&) const { abort(); }
inline void CNavBlockedQuadTreeNode::AddToIndexTable(long&, std::map<const CANavQuadTreeNode*, long>&) const { abort(); }
inline void CNavBlockedQuadTreeNode::SaveToFile(CAFile&, const std::map<const CANavQuadTreeNode*, long>&, bool, const C2DVector&) const { abort(); }
inline void CNavBlockedQuadTreeNode::ConvertIndexesToPointers(const std::map<long, CANavQuadTreeNode*>&) { abort(); }
inline CNavNavigableLeafNode::~CNavNavigableLeafNode() {}
inline bool CNavNavigableLeafNode::IsNeighbourOf(const CANavQuadTreeNode*) const { abort(); }
inline void CNavNavigableLeafNode::SetUpNeighboursWithLeaf(ENavQuadTreeNeighbours,CANavQuadTreeNode*) { abort(); }
inline void CNavNavigableLeafNode::SetUpNeighbours(ENavQuadTreeNeighbours,CANavQuadTreeNode*) { abort(); }
inline void CNavNavigableLeafNode::RemoveNeighbours() { abort(); }
inline bool CNavNavigableLeafNode::HasNeighbours() const { abort(); }
inline long CNavNavigableLeafNode::GetRegionID() const { abort(); }
inline ENavQuadTreeNodeType CNavNavigableLeafNode::GetNodeType() const { abort(); }
inline const CANavQuadTreeNode* CNavNavigableLeafNode::GetLeafNodeAt(const C2DVector&) const { abort(); }
inline bool CNavNavigableLeafNode::MakeRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&) { abort(); }
inline bool CNavNavigableLeafNode::AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&) { abort(); }
inline bool CNavNavigableLeafNode::RemoveRegionZero() { abort(); }
inline unsigned long CNavNavigableLeafNode::GetMemoryUsage(unsigned long&, unsigned long&, unsigned long&, unsigned long&) const { abort(); }
inline void CNavNavigableLeafNode::AddToIndexTable(long&, std::map<const CANavQuadTreeNode*, long>&) const { abort(); }
inline void CNavNavigableLeafNode::SaveToFile(CAFile&, const std::map<const CANavQuadTreeNode*, long>&, bool, const C2DVector&) const { abort(); }
inline void CNavNavigableLeafNode::ConvertIndexesToPointers(const std::map<long, CANavQuadTreeNode*>&) { abort(); }
static unsigned trial,nodes,neighbours,layers,columns,perLayer,blocked,leaves,freed,lines,queries,joins,regions,reports,clocks;
static CNavQuadTree* active;
static void check(bool ok,unsigned step) {
    if (!ok) { printf("trial %u step %u\n",trial,step); exit(1); }
}
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CBaseClassNonCopyable::CBaseClassNonCopyable() {}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
inline CNavQuadTree::~CNavQuadTree() {}
inline CNavBlockedQuadTreeNode::CNavBlockedQuadTreeNode(unsigned char level,unsigned char layer)
    : CANavQuadTreeNode(C2DVector(0,0),level,layer) { Blocked=true; }
CNavBlockedQuadTreeNode CNavQuadTree::BlockedNode(0,0);
inline CNavQuadTreeNode::~CNavQuadTreeNode() { ++freed; }
inline double FABLE_FASTCALL GFGetTime(){ ++clocks;return 4.5; }
inline void CNavQuadTreeNode::Initialise(const CNavQuadTree& tree, ENavQuadTreeNodeType& kind,std::vector<unsigned __int64>& ids) {
    check(&tree==active && tree.Initialising && ids.empty() && kind==NAV_QUAD_TREE_NON_LEAF_NODE,1);
    unsigned index=nodes%perLayer;
    check(QuadTreeLevel==0 && NavLayer==nodes/perLayer && Position.X==tree.MapPos.X+16+32*(index%columns)
       && Position.Y==tree.MapPos.Y+16+32*(index/columns),2);
    kind=(ENavQuadTreeNodeType)((trial+nodes)%3);
    if(kind==NAV_QUAD_TREE_BLOCKED_NODE) ++blocked;
    if(kind==NAV_QUAD_TREE_NAVIGABLE_NODE) ++leaves;
    ++nodes;
}
inline unsigned char CNavQuadTree::GetPreferabilityCostForNode(const CANavQuadTreeNode* node) const {
    check(node!=GetBlockedNode() && node->GetNavLayer()==(long)neighbours,3);
    return (unsigned char)(nodes+17);
}
inline void CNavQuadTree::InitialiseLines(std::vector<std::list<C2DLineF> >& result,const std::vector<C2DLineF>& input) const {
    check(result.empty() && input.empty(),4);++lines;
}
inline void CNavQuadTree::CalculateNeighbours(std::vector<CANavQuadTreeNode*>& level) const {
    check(level.size()==perLayer && nodes==(neighbours+1)*perLayer,5);
    for(unsigned i=0;i<level.size();++i) {
        unsigned index=neighbours*perLayer+i,kind=(trial+index)%3;
        check(level[i]!=0 && (level[i]==GetBlockedNode())==(kind==2),6);
        if(kind==1) {
            check(level[i]->GetPreferabilityCost()==(unsigned char)(index+18),7);
            check(level[i]->GetRegion()==0,28);
        }
    }
    ++neighbours;
}
inline void CNavQuadTree::JoinNavigationLayers(){check(neighbours==layers,8);++joins;}
inline void CNavQuadTree::SetUpRegions(long map){check(joins==1 && map==MapIndex,9);++regions;}
inline bool CNavQuadTree::IsActionPointReachable(const CNavigationPosition& pt) const {
    check(regions==1 && pt.Layer==(long)queries,10);++queries;
    return (trial+pt.Layer)%3==0;
}
inline unsigned long CNavQuadTree::GetMemoryUsage(unsigned long& a,unsigned long& b,unsigned long& c,unsigned long& d) const {
    check(Initialising && joins==1 && regions==1,11);
    a=nodes;b=blocked;c=leaves;d=a-b-c;++reports;return 0;
}
namespace std {
template<class T,class Alloc> inline typename list<T,Alloc>::iterator list<T,Alloc>::erase(iterator first,iterator last) {
    while(first!=last) erase(first++);
    return last;
}
// This fixture sorts the switchable line groups by the supplied comparator.
template<class It,class Less> inline void __fastcall sort(It first,It last,Less lt) {
    if(first==last)return;
    for(It i=first+1;i!=last;++i)
        for(It j=i;j!=first && lt(*j,*(j-1));--j) {
            pair<unsigned __int64,list<C2DLineF> > saved=*j;
            *j=*(j-1);*(j-1)=saved;
        }
}
}
typedef CNavQuadTree::CNavigationLayer Layer;
typedef CNavigationAreaUpdate::CNavigationLayerUpdate Input;
typedef void (CNavQuadTree::*LineBuilder)(std::vector<std::list<C2DLineF> >&,const std::vector<C2DLineF>&) const;
typedef void (CNavQuadTree::*NeighbourBuilder)(std::vector<CANavQuadTreeNode*>&) const;
typedef void (CNavQuadTree::*Join)();
typedef void (CNavQuadTree::*Regions)(long);
typedef bool (CNavQuadTree::*Reachable)(const CNavigationPosition&) const;
static void (*exercise)(CNavQuadTree&,CNavQuadTreeNode&);
template<LineBuilder fill,NeighbourBuilder connect,Join join,Regions build,Reachable canReach> struct Fixture {
    static void run(CNavQuadTree& tree,CNavQuadTreeNode& node) {
        std::vector<std::list<C2DLineF> > output;
        std::vector<C2DLineF> input;
        (tree.*fill)(output,input);
        std::vector<CANavQuadTreeNode*> cells;
        cells.push_back(&node);
        layers=1;
        (tree.*connect)(cells);
        (tree.*join)();
        tree.MapIndex=1;
        (tree.*build)(1);
        CNavigationPosition point;point.Layer=0;
        check((tree.*canReach)(point) && lines==1 && queries==1,26);
    }
    struct Init { Init(){exercise=run;} };
    static Init init;
};
template<LineBuilder a,NeighbourBuilder b,Join c,Regions d,Reachable e>
typename Fixture<a,b,c,d,e>::Init Fixture<a,b,c,d,e>::init;
template struct Fixture<&CNavQuadTree::InitialiseLines,&CNavQuadTree::CalculateNeighbours,
    &CNavQuadTree::JoinNavigationLayers,&CNavQuadTree::SetUpRegions,&CNavQuadTree::IsActionPointReachable>;
static void checkStorage() {
    CNavQuadTree tree;
    CNavigationAreaInit init;
    tree.ActionPoints=init.ActionPoints;
    tree.TransitionPoints=init.TransitionPoints;
    tree.TopologyWeights=init.TopologyWeights;
    tree.DetailedAreas=init.DetailedAreas;
    tree.NavigationLayers.reserve(1);
    Layer layer,other;
    layer.Nodes.resize(2,(CANavQuadTreeNode*)0);
    layer.SwitchableLineLists.Insert(43,std::list<C2DLineF>());
    layer.SwitchableLineLists.Insert(12,std::list<C2DLineF>());
    layer.SwitchableLineLists.Update();
    other=layer;
    check(other.Nodes.size()==2 && other.SwitchableLineLists.size()==2 && other.SwitchableLineLists[0].first==12,13);
    tree.Initialising=true;active=&tree;columns=perLayer=1;
    tree.MapPos.X=tree.MapPos.Y=0;
    ENavQuadTreeNodeType kind=NAV_QUAD_TREE_NON_LEAF_NODE;
    std::vector<unsigned __int64> ids;
    CNavQuadTreeNode node(C2DVector(16,16),0,0,tree,kind,ids);
    CNavNavigableLeafNode leaf(C2DVector(16,16),0,0,17);
    check(tree.GetPreferabilityCostForNode(&node)==18 && leaf.GetPreferabilityCost()==17,14);
    unsigned long a,b,c,d;
    check(exercise!=0,27);exercise(tree,node);
    tree.GetMemoryUsage(a,b,c,d);
    check(a==1 && d==1,15);
    check(GFGetTime()>0,16);
}
int main() {
    checkStorage();
    unsigned total=0;
    for(trial=0;trial<4096;++trial) {
        nodes=neighbours=blocked=leaves=freed=lines=queries=joins=regions=reports=clocks=0;
        CNavQuadTree tree;
        CNavigationAreaInit init;
        active=&tree;tree.Initialised=true;tree.Initialising=false;
        unsigned requested=trial%4;
        layers=requested?requested:1;
        columns=(trial/4)%5;
        unsigned rows=(trial/20)%4;
        perLayer=columns*rows;
        tree.MapIndex=trial-800;tree.MapWidth=(float)(32*columns+3);tree.MapHeight=(float)(32*rows+1);
        tree.MapPos.X=2;tree.MapPos.Y=-4;
        for(unsigned n=0;n<requested;++n) {
            Input input;
            for(unsigned b=0;b<(trial+n)%4;++b) {
                CNavigationAreaUpdate::CSwitchableBlockage block;
                block.UniqueID=100-b;
                input.SwitchableBlockages.push_back(block);
            }
            init.NavigationLayers.push_back(input);
        }
        CNavigationPosition point;
        point.Layer=0;point.Position=C2DVector(1,2);
        if(trial%11) init.NavRegionSeeds.push_back(point);
        for(unsigned n=0;n<trial%9;++n) {
            point.Layer=n;
            init.ActionPoints.push_back(point);
            init.TopologyWeights.push_back((unsigned char)n);
        }
        tree.Initialise(init);
        check(!tree.Initialising && clocks==1 && tree.TopologyWeights.size()==trial%9,17);
        if(!(trial%11)) {
            check(!joins && !nodes && !reports && !queries && tree.NavigationLayers.empty() && tree.ActionPoints.size()==trial%9,18);
            continue;
        }
        check(nodes==layers*perLayer && neighbours==layers && reports==1 && queries==trial%9 && lines==requested,19);
        check(freed==blocked+leaves,20);
        unsigned kept=0;
        for(unsigned j=0;j<trial%9;++j) if((j+trial)%3==0) {
            check(tree.ActionPoints[kept].Layer==(long)j,21);++kept;
        }
        check(tree.ActionPoints.size()==kept,22);
        for(unsigned layer=0;layer<layers;++layer) {
            Layer& value=tree.NavigationLayers[layer];
            unsigned groups=requested?(trial+layer)%4:0;
            check(value.SwitchableLineLists.size()==groups,23);
            for(unsigned k=0;k<groups;++k)check(value.SwitchableLineLists[k].first==101-groups+k,24);
            for(unsigned i=0;i<perLayer;++i) if(value.Nodes[i]!=tree.GetBlockedNode())delete value.Nodes[i];
        }
        check(freed==nodes,25);total+=nodes;
    }
    printf("4096 layer, blockage, node and reachability cases, %u root cells\n00a7a8d0_TEST PASS\n",total);
    return 0;
}

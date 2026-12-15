// Test uses the shared retail class layouts, constructors, child slots and STLport containers.
// Leaf: ?Initialise@CNavQuadTreeNode@@IAEXABVCNavQuadTree@@AAW4ENavQuadTreeNodeType@@AAV?$vector@_KV?$allocator@_K@std@@@std@@@Z
// Flags: none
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
#ifdef _MSC_VER
// Inline-budget: retail expands the recursive child constructor but calls the base constructor at all four sites.
#pragma inline_depth(1)
#endif
#include "engine/CNavQuadTreeNode.h"
#ifdef _MSC_VER
#pragma inline_depth()
#endif

#include "engine/CNavBlockedQuadTreeNode.h"
#include "engine/CNavSwitchableLeafNode.h"

#include <stdio.h>

typedef unsigned __int64 Identifier;
static int root_level, root_clear, root_same, root_switch, root_detail, root_pattern;
static unsigned tree_checks, cost_checks;
struct RecordedChild { const CANavQuadTreeNode* ptr; int kind; C2DVector pos; unsigned char level, layer, cost; Identifier id; };
static RecordedChild events[128];
static unsigned nevents;
static void record(const CANavQuadTreeNode* ptr,int kind,const C2DVector& pos,unsigned char level,unsigned char layer,unsigned char cost,Identifier id)
{
    if(nevents==128) abort();
    events[nevents].ptr=ptr; events[nevents].kind=kind; events[nevents].pos=pos; events[nevents].level=level;
    events[nevents].layer=layer; events[nevents].cost=cost;events[nevents].id=id; ++nevents;
}
const float g_QuadTreeLevelSizes[7]={32,16,8,4,2,1,.5f};
const float DELTA_NOTIONAL_ZERO=.0001f;
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CNavQuadTree::~CNavQuadTree() {}
CNavBlockedQuadTreeNode::CNavBlockedQuadTreeNode(unsigned char level,unsigned char layer)
    : CANavQuadTreeNode(C2DVector(0,0),level,layer) {}
CNavBlockedQuadTreeNode CNavQuadTree::BlockedNode(0,0);
static void releaseChild(CANavQuadTreeNode* p) { if (p!=CNavQuadTree::GetBlockedNode()) delete p; }
CNavQuadTreeNode::~CNavQuadTreeNode() {releaseChild(TLNode);releaseChild(TRNode);releaseChild(BLNode);releaseChild(BRNode);}
void CNavQuadTreeNode::SetTLNode(CANavQuadTreeNode* p) {releaseChild(TLNode);TLNode=p;}
void CNavQuadTreeNode::SetTRNode(CANavQuadTreeNode* p) {releaseChild(TRNode);TRNode=p;}
void CNavQuadTreeNode::SetBLNode(CANavQuadTreeNode* p) {releaseChild(BLNode);BLNode=p;}
void CNavQuadTreeNode::SetBRNode(CANavQuadTreeNode* p) {releaseChild(BRNode);BRNode=p;}
CNavNavigableLeafNode::CNavNavigableLeafNode(const C2DVector& pos,unsigned char l,unsigned char layer,unsigned char cost)
    : CANavQuadTreeNode(pos,l,layer) {record(this,1,pos,l,layer,cost,0);}
CNavSwitchableLeafNode::CNavSwitchableLeafNode(const C2DVector& pos,unsigned char l,unsigned char layer,unsigned char cost,const std::vector<Identifier>& ids)
    : CNavNavigableLeafNode(pos,l,layer,cost) {record(this,3,pos,l,layer,cost,ids.empty()?0:ids[0]);}
bool CNavQuadTreeNode::GoToHigherDetail(const std::vector<C2DBoxF>& areas)const {return root_detail!=0;}
static unsigned quadrant(const C2DVector& p){return (p.X>8?1:0)+(p.Y>16?2:0);}
bool CNavQuadTree::IsAreaClear(const CANavQuadTreeNode* n,bool& sw,std::vector<Identifier>& ids) const {
    ++tree_checks;
    if(n->QuadTreeLevel==root_level) { sw=root_switch!=0; if(sw)ids.push_back((Identifier(1)<<40)+123);return root_clear!=0; }
    if(n->QuadTreeLevel>root_level+1){sw=false;return true;}
    unsigned q=quadrant(n->GetPosition()),val=(root_pattern>>(q*2))&3;
    sw=val==3; if(sw)ids.push_back((Identifier(1)<<40)+600+q);return val<=1;
}
bool CNavQuadTree::IsAreaAllSamePreferability(const CANavQuadTreeNode* n)const {
    if(n->QuadTreeLevel==root_level)return root_same!=0;
    if(n->QuadTreeLevel>root_level+1)return true;
    return ((root_pattern>>(2*quadrant(n->GetPosition())))&3)!=0;
}
unsigned char CNavQuadTree::GetPreferabilityCostForNode(const CANavQuadTreeNode* n)const {++cost_checks;return (unsigned char)(40+quadrant(n->GetPosition()));}
const CSmallVector<const CANavQuadTreeNode*, 8>* CANavQuadTreeNode::GetNeighbours() const { return 0; }
CSmallVector<const CANavQuadTreeNode*, 8>* CANavQuadTreeNode::GetNeighbours() { return 0; }
bool CANavQuadTreeNode::IsNeighbourOf(const CANavQuadTreeNode*) const { return 0; }
const CNavRegion* CANavQuadTreeNode::GetRegion() const { return 0; }
unsigned char CANavQuadTreeNode::GetPreferabilityCost() const { return 0; }
bool CANavQuadTreeNode::IsSwitchable() const { return 0; }
bool CANavQuadTreeNode::IsSwitchableOn(unsigned __int64) const { return 0; }
void CANavQuadTreeNode::SetUpNeighboursWithLeaf(enum ENavQuadTreeNeighbours, CANavQuadTreeNode*) { }
void CANavQuadTreeNode::SetUpNeighbours(enum ENavQuadTreeNeighbours, CANavQuadTreeNode*) { }
void CANavQuadTreeNode::CalculateChildrenNeighbours() { }
void CANavQuadTreeNode::RemoveNeighbours() { }
const CANavQuadTreeNode* CNavQuadTreeNode::GetLeafNodeAt(const C2DVector& pos) const { return 0; }
bool CNavQuadTreeNode::MakeRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&) { return 0; }
bool CNavQuadTreeNode::AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&) { return 0; }
bool CNavQuadTreeNode::RemoveRegionZero() { return 0; }
unsigned long CNavQuadTreeNode::GetMemoryUsage(unsigned long&, unsigned long&, unsigned long&, unsigned long&) const { return 0; }
void CNavQuadTreeNode::SetUpNeighboursWithLeaf(ENavQuadTreeNeighbours, CANavQuadTreeNode*) { }
void CNavQuadTreeNode::SetUpNeighbours(ENavQuadTreeNeighbours, CANavQuadTreeNode*) { }
void CNavQuadTreeNode::CalculateChildrenNeighbours() { }
void CNavQuadTreeNode::RemoveNeighbours() { }
void CNavQuadTreeNode::AddToIndexTable(long&, std::map<const CANavQuadTreeNode*, long>&) const { }
void CNavQuadTreeNode::SaveToFile(CAFile&, const std::map<const CANavQuadTreeNode*, long>&, bool, const C2DVector&) const { }
void CNavQuadTreeNode::ConvertIndexesToPointers(const std::map<long, CANavQuadTreeNode*>&) { }
bool CNavQuadTreeNode::HasNeighbours() const { return 0; }
long CNavQuadTreeNode::GetRegionID() const { return 0; }
ENavQuadTreeNodeType CNavQuadTreeNode::GetNodeType() const { return NAV_QUAD_TREE_NON_LEAF_NODE; }
bool CNavNavigableLeafNode::HasNeighbours() const { return 0; }
long CNavNavigableLeafNode::GetRegionID() const { return 0; }
ENavQuadTreeNodeType CNavNavigableLeafNode::GetNodeType() const { return NAV_QUAD_TREE_NON_LEAF_NODE; }
const CANavQuadTreeNode* CNavNavigableLeafNode::GetLeafNodeAt(const C2DVector&) const { return 0; }
bool CNavNavigableLeafNode::MakeRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&) { return 0; }
bool CNavNavigableLeafNode::AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&) { return 0; }
bool CNavNavigableLeafNode::RemoveRegionZero() { return 0; }
unsigned long CNavNavigableLeafNode::GetMemoryUsage(unsigned long&, unsigned long&, unsigned long&, unsigned long&) const { return 0; }
void CNavNavigableLeafNode::AddToIndexTable(long&, std::map<const CANavQuadTreeNode*, long>&) const { }
void CNavNavigableLeafNode::SaveToFile(CAFile&, const std::map<const CANavQuadTreeNode*, long>&, bool, const C2DVector&) const { }
void CNavNavigableLeafNode::ConvertIndexesToPointers(const std::map<long, CANavQuadTreeNode*>&) { }
bool CNavSwitchableLeafNode::HasNeighbours() const { return 0; }
long CNavSwitchableLeafNode::GetRegionID() const { return 0; }
ENavQuadTreeNodeType CNavSwitchableLeafNode::GetNodeType() const { return NAV_QUAD_TREE_NON_LEAF_NODE; }
bool CNavSwitchableLeafNode::MakeRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&) { return 0; }
bool CNavSwitchableLeafNode::AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&) { return 0; }
bool CNavSwitchableLeafNode::RemoveRegionZero() { return 0; }
unsigned long CNavSwitchableLeafNode::GetMemoryUsage(unsigned long&, unsigned long&, unsigned long&, unsigned long&) const { return 0; }
void CNavSwitchableLeafNode::SaveToFile(CAFile&, const std::map<const CANavQuadTreeNode*, long>&, bool, const C2DVector&) const { }
bool CNavBlockedQuadTreeNode::HasNeighbours() const { return 0; }
long CNavBlockedQuadTreeNode::GetRegionID() const { return 0; }
ENavQuadTreeNodeType CNavBlockedQuadTreeNode::GetNodeType() const { return NAV_QUAD_TREE_NON_LEAF_NODE; }
const CANavQuadTreeNode* CNavBlockedQuadTreeNode::GetLeafNodeAt(const C2DVector&) const { return 0; }
bool CNavBlockedQuadTreeNode::MakeRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&) { return 0; }
bool CNavBlockedQuadTreeNode::AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&) { return 0; }
bool CNavBlockedQuadTreeNode::RemoveRegionZero() { return 0; }
unsigned long CNavBlockedQuadTreeNode::GetMemoryUsage(unsigned long&, unsigned long&, unsigned long&, unsigned long&) const { return 0; }
void CNavBlockedQuadTreeNode::AddToIndexTable(long&, std::map<const CANavQuadTreeNode*, long>&) const { }
void CNavBlockedQuadTreeNode::SaveToFile(CAFile&, const std::map<const CANavQuadTreeNode*, long>&, bool, const C2DVector&) const { }
void CNavBlockedQuadTreeNode::ConvertIndexesToPointers(const std::map<long, CANavQuadTreeNode*>&) { }


void CNavQuadTreeNode::Initialise(const CNavQuadTree& quad_tree, ENavQuadTreeNodeType& type_node_should_be,
                                  std::vector<unsigned __int64>& unique_ids_blocking)
{
    LeafNode = false;
    type_node_should_be = NAV_QUAD_TREE_NAVIGABLE_NODE;
    bool can_split_further = QuadTreeLevel < 5 || (QuadTreeLevel < 6 && GoToHigherDetail(quad_tree.GetDetailedAreas()));
    bool blockage_is_switchable;
    if (!quad_tree.IsAreaClear(this, blockage_is_switchable, unique_ids_blocking) ||
        (can_split_further && !quad_tree.IsAreaAllSamePreferability(this))) {
        if (can_split_further) {
            type_node_should_be = NAV_QUAD_TREE_NON_LEAF_NODE;
            float quarter_size = GetSize() * 0.25f;
            ENavQuadTreeNodeType tl_type = NAV_QUAD_TREE_NON_LEAF_NODE;
            std::vector<unsigned __int64> tl_unique_ids_blocking;
            {
                C2DVector tlpos(Position.X - quarter_size, Position.Y - quarter_size);
                TLNode = new CNavQuadTreeNode(tlpos, QuadTreeLevel + 1, NavLayer, quad_tree, tl_type, tl_unique_ids_blocking);
                switch (tl_type) {
                case NAV_QUAD_TREE_BLOCKED_NODE:
                    SetTLNode(quad_tree.GetBlockedNode());
                    break;
                case NAV_QUAD_TREE_SWITCHABLE_NODE:
                    SetTLNode(new CNavSwitchableLeafNode(tlpos, QuadTreeLevel + 1, NavLayer,
                        quad_tree.GetPreferabilityCostForNode(TLNode), tl_unique_ids_blocking));
                    break;
                case NAV_QUAD_TREE_NAVIGABLE_NODE:
                    SetTLNode(new CNavNavigableLeafNode(tlpos, QuadTreeLevel + 1, NavLayer,
                        quad_tree.GetPreferabilityCostForNode(TLNode)));
                    break;
                }
            }
            ENavQuadTreeNodeType tr_type = NAV_QUAD_TREE_NON_LEAF_NODE;
            std::vector<unsigned __int64> tr_unique_ids_blocking;
            {
                C2DVector trpos(Position.X + quarter_size, Position.Y - quarter_size);
                TRNode = new CNavQuadTreeNode(trpos, QuadTreeLevel + 1, NavLayer, quad_tree, tr_type, tr_unique_ids_blocking);
                switch (tr_type) {
                case NAV_QUAD_TREE_BLOCKED_NODE:
                    SetTRNode(quad_tree.GetBlockedNode());
                    break;
                case NAV_QUAD_TREE_SWITCHABLE_NODE:
                    SetTRNode(new CNavSwitchableLeafNode(trpos, QuadTreeLevel + 1, NavLayer,
                        quad_tree.GetPreferabilityCostForNode(TRNode), tr_unique_ids_blocking));
                    break;
                case NAV_QUAD_TREE_NAVIGABLE_NODE:
                    SetTRNode(new CNavNavigableLeafNode(trpos, QuadTreeLevel + 1, NavLayer,
                        quad_tree.GetPreferabilityCostForNode(TRNode)));
                    break;
                }
            }
            ENavQuadTreeNodeType bl_type = NAV_QUAD_TREE_NON_LEAF_NODE;
            std::vector<unsigned __int64> bl_unique_ids_blocking;
            {
                C2DVector blpos(Position.X - quarter_size, Position.Y + quarter_size);
                BLNode = new CNavQuadTreeNode(blpos, QuadTreeLevel + 1, NavLayer, quad_tree, bl_type, bl_unique_ids_blocking);
                switch (bl_type) {
                case NAV_QUAD_TREE_BLOCKED_NODE:
                    SetBLNode(quad_tree.GetBlockedNode());
                    break;
                case NAV_QUAD_TREE_SWITCHABLE_NODE:
                    SetBLNode(new CNavSwitchableLeafNode(blpos, QuadTreeLevel + 1, NavLayer,
                        quad_tree.GetPreferabilityCostForNode(BLNode), bl_unique_ids_blocking));
                    break;
                case NAV_QUAD_TREE_NAVIGABLE_NODE:
                    SetBLNode(new CNavNavigableLeafNode(blpos, QuadTreeLevel + 1, NavLayer,
                        quad_tree.GetPreferabilityCostForNode(BLNode)));
                    break;
                }
            }
            ENavQuadTreeNodeType br_type = NAV_QUAD_TREE_NON_LEAF_NODE;
            std::vector<unsigned __int64> br_unique_ids_blocking;
            {
                C2DVector brpos(Position.X + quarter_size, Position.Y + quarter_size);
                BRNode = new CNavQuadTreeNode(brpos, QuadTreeLevel + 1, NavLayer, quad_tree, br_type, br_unique_ids_blocking);
                switch (br_type) {
                case NAV_QUAD_TREE_BLOCKED_NODE:
                    SetBRNode(quad_tree.GetBlockedNode());
                    break;
                case NAV_QUAD_TREE_SWITCHABLE_NODE:
                    SetBRNode(new CNavSwitchableLeafNode(brpos, QuadTreeLevel + 1, NavLayer,
                        quad_tree.GetPreferabilityCostForNode(BRNode), br_unique_ids_blocking));
                    break;
                case NAV_QUAD_TREE_NAVIGABLE_NODE:
                    SetBRNode(new CNavNavigableLeafNode(brpos, QuadTreeLevel + 1, NavLayer,
                        quad_tree.GetPreferabilityCostForNode(BRNode)));
                    break;
                }
            }
            if (tl_type == NAV_QUAD_TREE_BLOCKED_NODE && tr_type == NAV_QUAD_TREE_BLOCKED_NODE &&
                bl_type == NAV_QUAD_TREE_BLOCKED_NODE && br_type == NAV_QUAD_TREE_BLOCKED_NODE)
                type_node_should_be = NAV_QUAD_TREE_BLOCKED_NODE;
        } else if (blockage_is_switchable) {
            type_node_should_be = NAV_QUAD_TREE_SWITCHABLE_NODE;
        } else {
            type_node_should_be = NAV_QUAD_TREE_BLOCKED_NODE;
        }
    }
}

static int check(int l,int detail,int clear,int same,int sw,unsigned patt){
    root_level=l;root_detail=detail;root_clear=clear;root_same=same;root_switch=sw;root_pattern=patt;tree_checks=0;cost_checks=0;nevents=0;
    CNavQuadTree tree;
    ENavQuadTreeNodeType result=NAV_QUAD_TREE_SWITCHABLE_NODE;
    std::vector<Identifier> ids;
    CNavQuadTreeNode root(C2DVector(8,16),(unsigned char)l,3,tree,result,ids);
    if(ids.size()!=(sw?1:0)||(sw&&ids[0]!=(Identifier(1)<<40)+123))return 1;
    bool splittable=l<5||(l==5&&detail!=0);bool splits=splittable&&(!clear||!same);
    CANavQuadTreeNode* n[4]={root.TLNode,root.TRNode,root.BLNode,root.BRNode};
    if(!splits)return result!=(clear?1:(sw?3:2))||n[0]||n[1]||n[2]||n[3]||tree_checks!=1||cost_checks;
    bool allBlocked=true;
    for(unsigned q=0;q!=4;++q){
        unsigned val=(patt>>(2*q))&3;bool childCanSplit=l+1<5||(l+1==5&&detail!=0);
        unsigned want=val==0&&!childCanSplit?1:val;
        if(childCanSplit&&(val==2||val==3))want=0;
        allBlocked=allBlocked&&want==2;
        if(!n[q])return 2;
        if(want==2){if(n[q]!=tree.GetBlockedNode())return 3;continue;}
        float d=g_QuadTreeLevelSizes[l]*.25f;const C2DVector& pos=n[q]->GetPosition();
        if(pos.X!=8+(q&1?d:-d)||pos.Y!=16+(q&2?d:-d))return 4;
        if(want==0)continue;
        const RecordedChild* hit=0;
        for(unsigned j=0;j<nevents;++j) if(events[j].ptr==n[q])hit=&events[j];
        if(!hit||hit->kind!=(int)want||hit->cost!=40+q||hit->level!=l+1||hit->layer!=3)return 5;
        if(want==3&&hit->id!=(Identifier(1)<<40)+600+q)return 6;
    }
    return result!=(allBlocked?2:0);
}
int main(){
 for(int level=3;level<=6;++level)for(int d=0;d<2;++d)for(int a=0;a<2;++a)for(int b=0;b<2;++b)for(int sw=0;sw<2;++sw)
 for(unsigned pm=0;pm<256;++pm){int code=check(level,d,a,b,sw,pm);if(code){printf("failure %d %d %d %d %d %u %d\n",level,d,a,b,sw,pm,code);return 1;}}
 puts("00a79b30_TEST PASS");return 0;
}
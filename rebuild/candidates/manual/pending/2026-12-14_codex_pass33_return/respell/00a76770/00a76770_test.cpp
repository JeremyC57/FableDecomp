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

class CAFile {};
inline CNavQuadTreeNode::CNavQuadTreeNode(const C2DVector& pos,unsigned char level,unsigned char layer,CAFile&)
    :CANavQuadTreeNode(pos,level,layer),TLNode(0),TRNode(0),BLNode(0),BRNode(0) { LeafNode=false; }
inline bool CNavQuadTreeNode::HasNeighbours() const { abort(); }
inline long CNavQuadTreeNode::GetRegionID() const { abort(); }
inline ENavQuadTreeNodeType CNavQuadTreeNode::GetNodeType() const { return NAV_QUAD_TREE_NON_LEAF_NODE; }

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
    using CNavQuadTreeNode::GetLeafNodeAt;
    void configure(unsigned char level,unsigned char layer){QuadTreeLevel=level;NavLayer=layer;}
    using CNavQuadTreeNode::SetTRNode;
    using CNavQuadTreeNode::SetBLNode;
    using CNavQuadTreeNode::SetBRNode;
    using CNavQuadTreeNode::RemoveRegionZero;
};

#ifndef NAV_TEST_DESTRUCTOR
inline CNavQuadTreeNode::~CNavQuadTreeNode(){}
#endif
#ifndef NAV_TEST_REGION
inline bool CNavQuadTreeNode::RemoveRegionZero(){abort();}
#endif
const float g_QuadTreeLevelSizes[]={32,16,8,4,2,1,0.5f};
int main(){
    CAFile f;
    Branch b(f);
    CNavBlockedQuadTreeNode* shared=CNavQuadTree::GetBlockedNode();
    Child a(0,1),c(1,1),d(2,1),e(3,1); Child* children[]={&a,&c,&d,&e};
    CANavQuadTreeNode** fields[]={&b.TLNode,&b.TRNode,&b.BLNode,&b.BRNode};
    for(int i=0;i<6912;++i){
        int mask=i%16,x=(i/16)%3-1,y=(i/48)%3-1,level=(i/144)%6;
        unsigned char layer=(unsigned char)(i*157);
        b.configure(level,layer);
        for(int j=0;j<4;++j)*fields[j]=mask&(1<<j)?shared:children[j];
        calls=0;
        int slot=(y>=0?2:0)+(x>=0?1:0);
        const CANavQuadTreeNode* got=b.GetLeafNodeAt(C2DVector(x*0.125f,y*0.125f));
        assert(got==*fields[slot] && calls==(got!=shared));
        if(got==shared){
            float quarter=g_QuadTreeLevelSizes[level]*0.25f;
            assert(got->GetPosition().X==(x<0?-quarter:quarter));
            assert(got->GetPosition().Y==(y<0?-quarter:quarter));
            assert(got->GetNavLayer()==layer && reinterpret_cast<const unsigned char*>(got)[12]==level+1);
        }
    }
    b.TLNode=b.TRNode=b.BLNode=b.BRNode=0;
    printf("00a76770_TEST PASS 6912 cases\n");
    return 0;
}

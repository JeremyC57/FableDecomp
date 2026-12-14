#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_TEST_LINK_SUBJECT
#ifdef FABLE_TEST_NAV_FILE_OWNERS
#define FABLE_RETAIL_CAFILE_READVAR_DECL
#endif
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_CNAVQUADTREE_GETBLOCKEDNODE
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_NAV_REGION_PACK_ID_PASS32
#define FABLE_RETAIL_NAV_QUAD_TREE_BLOCKED_NODE_ACCESS_PASS32
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DCOORDI_TOFLOAT
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREENODE
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_CNAVSWITCHABLELEAFNODE
#define FABLE_RETAIL_CNAVIGATIONPOSITION_CTORS
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/CCachedFile.h"
#include "engine/CNavQuadTree.h"
#include "engine/CNavBlockedQuadTreeNode.h"
#include "engine/CNavQuadTreeNode.h"
#include "engine/CNavSwitchableLeafNode.h"
#include "engine/CASuspendableProcess.h"
#include "engine/C2DBoxI.h"
#include "engine/GFGetTime.h"
#include "engine/CFileInformation.h"
#ifndef FABLE_TEST_WITH_BLOCKED_OWNER
inline CNavBlockedQuadTreeNode::CNavBlockedQuadTreeNode(unsigned char level,unsigned char layer)
{
    Position.X=Position.Y=-1.0f;
    QuadTreeLevel=level;
    NavLayer=layer;
    Blocked=LeafNode=true;
}
CNavBlockedQuadTreeNode CNavQuadTree::BlockedNode(0,0);
#endif
inline CANavQuadTreeNode::~CANavQuadTreeNode() {}
inline const CSmallVector<const CANavQuadTreeNode*,8>* CANavQuadTreeNode::GetNeighbours() const { abort(); }
inline CSmallVector<const CANavQuadTreeNode*,8>* CANavQuadTreeNode::GetNeighbours() { abort(); }
inline bool CANavQuadTreeNode::HasNeighbours() const { abort(); }
inline bool CANavQuadTreeNode::IsNeighbourOf(const CANavQuadTreeNode*) const { abort(); }
inline long CANavQuadTreeNode::GetRegionID() const { abort(); }
inline ENavQuadTreeNodeType CANavQuadTreeNode::GetNodeType() const { abort(); }
inline const CNavRegion* CANavQuadTreeNode::GetRegion() const { abort(); }
inline unsigned char CANavQuadTreeNode::GetPreferabilityCost() const { abort(); }
inline bool CANavQuadTreeNode::IsSwitchable() const { abort(); }
inline bool CANavQuadTreeNode::IsSwitchableOn(unsigned __int64) const { abort(); }
inline const CANavQuadTreeNode* CANavQuadTreeNode::GetLeafNodeAt(const C2DVector&) const { abort(); }
inline bool CANavQuadTreeNode::MakeRegion(const CNavRegion*,std::list<CANavQuadTreeNode*>&) { abort(); }

namespace {
int opened,closed,converted,clocks,breaths,released,switches,version;
char buffer[2048];int length,position;
bool suspend;
CASuspendableProcess* expected;
template<class T> void put(T v) {
    assert(length+sizeof(T)<=sizeof(buffer)); memcpy(buffer+length,&v,sizeof(T)); length+=sizeof(T);
}
class Process : public CASuspendableProcess {
public:
    Process():CASuspendableProcess(false,1,0) {}
    void RunSuspendableProcess(){abort();}
    bool SuspendSuspendableProcess(){abort();return false;}
    void Restart(){abort();}
    void SuspendableProcess(){++breaths;}
};
}
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CBaseClassNonCopyable::CBaseClassNonCopyable() {}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
inline CASuspendableProcess::CASuspendableProcess(bool,long,float) {}
inline CASuspendableProcess::~CASuspendableProcess() {}
inline void CASuspendableProcess::SuspendableProcess(){abort();}
inline CNavQuadTree::~CNavQuadTree() {}
inline CWideString::CWideString():storage_(0) {}
inline CWideString::~CWideString() {}
inline CAFile::~CAFile() {}
inline bool CAFile::IsIOFinished() const{return true;}
inline long CAFile::GetAlignment() const{return 1;}
inline CFileInformation CAFile::GetFileInformation(){abort();}
inline CCachedFile::CCachedFile(long n){assert(n==307200||n==0);Opened=false;}
inline void CCachedFile::OpenFromFile(CAFile& in,CASuspendableProcess* p){
    assert(this!=&in && p==expected && !Opened);Opened=true;++opened;
}
inline void CCachedFile::Open(const CWideString&,FileAccessType,unsigned long){abort();}
inline void CCachedFile::Close(){if(Opened)++closed;Opened=false;}
inline void CCachedFile::Read(void* p,long n,CASuspendableProcess* ps){
    assert(Opened && (position ? !ps : ps==expected) && n>0 && position+n<=length);
    memcpy(p,buffer+position,n);position+=n;
}
inline void CCachedFile::Write(const void*,long,CASuspendableProcess*){abort();}
inline void CCachedFile::SetPosition(long){abort();}
inline void CCachedFile::MovePosition(long){abort();}
inline long CCachedFile::GetPosition()const{return position;}
inline void CCachedFile::SetLength(long){abort();}
inline long CCachedFile::GetLength()const{return length;}
inline bool CCachedFile::IsOpen()const{return Opened;}
inline CWideString CCachedFile::GetPathname()const{abort();}
inline CAFile* CCachedFile::Clone()const{abort();}
inline double __fastcall GFGetTime(){return (suspend?-0.01:0.01)*++clocks;}

typedef std::map<long,CANavQuadTreeNode*> Index;
inline bool CANavQuadTreeNode::AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion*,std::list<CANavQuadTreeNode*>&){abort();}
inline bool CANavQuadTreeNode::RemoveRegionZero(){abort();}
inline unsigned long CANavQuadTreeNode::GetMemoryUsage(unsigned long&,unsigned long&,unsigned long&,unsigned long&) const{abort();}
inline void CANavQuadTreeNode::SetUpNeighboursWithLeaf(ENavQuadTreeNeighbours,CANavQuadTreeNode*){abort();}
inline void CANavQuadTreeNode::SetUpNeighbours(ENavQuadTreeNeighbours,CANavQuadTreeNode*){abort();}
inline void CANavQuadTreeNode::CalculateChildrenNeighbours(){abort();}
inline void CANavQuadTreeNode::RemoveNeighbours(){abort();}
inline void CANavQuadTreeNode::AddToIndexTable(long&,std::map<const CANavQuadTreeNode*,long>&)const{abort();}
inline void CANavQuadTreeNode::SaveToFile(CAFile&,const std::map<const CANavQuadTreeNode*,long>&,bool,const C2DVector&)const{abort();}
inline void CANavQuadTreeNode::ConvertIndexesToPointers(const Index& ids){assert(ids.size()>=1);++converted;}
inline CNavQuadTreeNode::CNavQuadTreeNode(const C2DVector& p,unsigned char q,unsigned char l,CAFile&){
    Position=p;QuadTreeLevel=q;NavLayer=l;LeafNode=Blocked=false;
}
inline CNavNavigableLeafNode::CNavNavigableLeafNode(const C2DVector& p,unsigned char q,unsigned char l,CAFile&,const std::list<CNavRegion>&,bool read){
    assert(read==(version>=7));Position=p;QuadTreeLevel=q;NavLayer=l;LeafNode=true;Blocked=false;
}
typedef std::pair<unsigned __int64,bool> Identifier;
inline CNavSwitchableLeafNode::CNavSwitchableLeafNode(const C2DVector& p,unsigned char q,unsigned char l,CAFile& f,const std::list<CNavRegion>& r,bool b)
    : CNavNavigableLeafNode(p,q,l,f,r,b) {
    UniqueIDsOpen.push_back(Identifier(101,true));UniqueIDsOpen.push_back(Identifier(39,true));++switches;
}
inline void CNavSwitchableLeafNode::SetAsBlocked(unsigned __int64 id,bool b){
    assert(!b && (id==39 || id==101));++released;
}
typedef std::pair<unsigned __int64,CANavQuadTreeNode*> Entry;
typedef CKeyPairCompareLess<unsigned __int64,CANavQuadTreeNode*> Less;
typedef CANavQuadTreeNode* Node;
typedef std::list<C2DLineF> Lines;
typedef std::pair<unsigned __int64,Lines> LinePair;
namespace std {
template<class T,class A> inline vector<T,A>& vector<T,A>::operator=(const vector<T,A>& rhs){
    assert(rhs.empty() && empty());return *this;
}
template vector<Node>& vector<Node>::operator=(const vector<Node>&);
template vector<Lines>& vector<Lines>::operator=(const vector<Lines>&);
template vector<LinePair>& vector<LinePair>::operator=(const vector<LinePair>&);
template<> inline void __cdecl _Rb_global<bool>::_Rebalance(_Rb_tree_node_base* n,_Rb_tree_node_base*& root){
    assert(root && n);n->_M_color=true;
}
template<> inline void __fastcall sort(Entry* first,Entry* last,Less cmp){
    for(Entry* i=first;i!=last;++i)
        for(Entry* j=i;j!=first && cmp(*j,j[-1]);--j){Entry tmp=*j;*j=j[-1];j[-1]=tmp;}
}
}
template<class T> static void require(T method) { assert(method!=0); }
static void checkServices(CCachedFile& f) {
    Index table;
    table.insert(Index::value_type(0,CNavQuadTree::GetBlockedNode()));
    assert(table.size()==1);
    require(&CCachedFile::OpenFromFile);
#ifndef FABLE_TEST_NAV_FILE_OWNERS
    require<void(CAFile::*)(int&,CASuspendableProcess*)>(&CAFile::ReadVar<int>);
#endif
    require(&std::vector<CNavigationPosition>::reserve);
    require(&GFGetTime);
    require(&std::sort<Entry*,Less>);
    std::list<CNavRegion> links;
    C2DVector pos(14.0f,27.0f);
    CNavQuadTreeNode branch(pos,1,2,f);
    CNavNavigableLeafNode leaf(pos,2,3,f,links,false);
    CNavSwitchableLeafNode gate(pos,3,4,f,links,false);
    gate.SetAsBlocked(39,false);
    assert(gate.UniqueIDsOpen.size()==2 && !branch.LeafNode && leaf.LeafNode && released==1);
}
int main(){
    CCachedFile in(0); Process proc; expected=&proc; checkServices(in);
    C2DBoxI box;box.Initialise(14,-24,150,150);
    int cases=0;
    for(version=4;version<=8;++version) for(int mode=0;mode<4;++mode)
    for(int n=0;n<4;++n) for(int layers=0;layers<4;++layers)
    for(int count=0;count<4;++count) for(int tick=0;tick<2;++tick) {
        CNavQuadTree tree;tree.Initialised=false;
        opened=closed=converted=clocks=breaths=released=switches=length=position=0;
        suspend=tick!=0;
        put(0L);put(version);
        int kind=version<6 && mode==3?0:mode;
        put(float(32*n));put(32.0f);put(count);put(count);
        for(int j=0;j<count;++j){put(0.25f+j);put(3.0f-j);put(j);}
        put(layers);put(layers*n);
        for(int j=0;j<layers*n;++j){
            if(version>=6)put(bool(kind==3));
            put(true);put(bool(kind==0));
            if(kind) {
                put(bool(kind!=1));put((unsigned char)2);put((unsigned char)(j/n));
                put(float(j));put(-2.5f);put(j+1);
            }
        }
        put(0xacbdef12UL);memcpy(buffer,&length,4);
        bool ok=tree.LoadFromFile(in,13,box,proc);
        assert(opened==1 && closed==1 && ok==(version>=5) && tree.Initialised==ok);
        ++cases;
        if(!ok){assert(position==8 && !clocks);continue;}
        assert(position==length && converted==n*layers && tree.MapIndex==13);
        assert(tree.Regions.size()==count && tree.ActionPoints.size()==count);
        for(int j=0;j<count;++j){
            const CNavigationPosition& ap=tree.ActionPoints[j];
            assert(ap.Position.X==14.25f+j && ap.Position.Y==-21.0f-j && ap.Layer==j);
        }
        assert(tree.NavigationLayers.size()==layers && breaths==(tick?clocks-1:0));
        assert(switches==(kind==3?n*layers:0) && released==2*switches);
        for(int j=0;j<layers;++j){
            const CArray<Node>& row=tree.NavigationLayers[j].Nodes;assert(row.size()==n);
            for(int k=0;k<n;++k){
                Node node=row[k];
                if(!kind){assert(node==CNavQuadTree::GetBlockedNode() && node->NavLayer==layers-1);continue;}
                assert(node->Position.X==14.0f+j*n+k && node->Position.Y==-26.5f && node->QuadTreeLevel==2);
                assert(node->LeafNode==(kind!=1) && node->NavLayer==j);
                delete node;
            }
        }
    }
    printf("00a7af60_TEST PASS %d files\n",cases);
    return 0;
}

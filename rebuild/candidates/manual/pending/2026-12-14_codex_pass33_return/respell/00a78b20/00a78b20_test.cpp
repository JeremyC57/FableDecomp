#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_NAV_QUAD_TREE_BLOCKED_NODE_ACCESS_PASS32
#define FABLE_RETAIL_CNAVQUADTREE_GETBLOCKEDNODE
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_FOR_EACH_BODY
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include "fable_compiler.h"
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CANAVQUADTREENODE

#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_CNAVQUADTREE_SAVETOFILE
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_CNAVIGATIONPOSITION_CTORS
#define FABLE_RETAIL_CAFILE_WRITEVAR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "stlport/fable_algorithm.h"
#include "engine/CAFile.h"
#include "engine/CNavQuadTree.h"
#include "engine/CNavBlockedQuadTreeNode.h"
#include "engine/CNavigationPosition.h"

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
inline bool CANavQuadTreeNode::AddNavigableNodeNeighbouringSwitchableNodeToRegion(
    const CNavRegion* region,std::list<CANavQuadTreeNode*>& pending)
{
    assert(this==CNavQuadTree::GetBlockedNode() && region && pending.empty());
    return false;
}
inline bool CANavQuadTreeNode::RemoveRegionZero()
{
    assert(this==CNavQuadTree::GetBlockedNode());
    return true;
}
inline unsigned long CANavQuadTreeNode::GetMemoryUsage(unsigned long&,unsigned long&,unsigned long&,unsigned long&) const { abort(); }

class CSaveNavigationPositionToFile {                                // FableWin.pdb ??0CSaveNavigationPositionToFile@@QAE@AAVCAFile@@ABVC2DVector@@@Z
public:
    CSaveNavigationPositionToFile(CAFile& file, const C2DVector& mapPos) : File(&file), MapPos(mapPos) { }
    void operator()(const CNavigationPosition& pos) const            // FableWin.pdb ??RCSaveNavigationPositionToFile@@QBEXABVCNavigationPosition@@@Z
    {
        CNavigationPosition relative(pos.Position - MapPos, pos.Layer);
        File->WriteVar(relative);
    }
private:
    CAFile*   File;                                                  // +0x00
    C2DVector MapPos;                                                // +0x04
};


typedef std::map<const CANavQuadTreeNode*, long> Table;
namespace std {
#ifndef FABLE_TEST_REAL_POSITION_WRITER
template CSaveNavigationPositionToFile FABLE_FASTCALL for_each(const CNavigationPosition*, const CNavigationPosition*, CSaveNavigationPositionToFile);
#endif
// The production table starts with the private blocked sentinel at index zero.
// Test node slots check numbering separately, so the only actual insert is the root.
template<> inline void __cdecl _Rb_global<bool>::_Rebalance(_Rb_tree_node_base* n, _Rb_tree_node_base*& top)
{
    assert(n==top);
    n->_M_color=true;
}
}
namespace {
struct File { void** ops; unsigned char bytes[256]; long cursor; long seeks; };
struct Node { void** ops; long id; };
struct Vector { void* first; void* last; void* limit; };
struct Layer { Vector nodes; char other[28]; };
struct Link { Link* next; Link* prev; };
struct Point { float x,y; long layer; };
struct Storage { unsigned long bytes[34]; };
long assigned,saved;
const Table* indexTable;
File destination;
void __fastcall write(File* f,void*,const void* p,long len,void* process) {
    assert(f==&destination && !process && len>0 && f->cursor+len<=256);
    memcpy(f->bytes+f->cursor,p,len);
    f->cursor+=len;
}
void __fastcall seek(File* f,void*,long pos) {
    assert(f==&destination && pos>=0 && pos<256);
    ++f->seeks; f->cursor=pos;
}
long __fastcall tell(File* f,void*) { assert(f==&destination); return f->cursor; }
void __fastcall addIndex(Node* node,void*,long& id,Table& table) {
    assert(id==assigned+1 && node->id==id);
    if(!assigned) indexTable=&table;
    assert(indexTable==&table && table.size()==1);
    ++assigned; ++id;
}
void __fastcall saveNode(Node* node,void*,File& f,const Table& table,bool top,const C2DVector& pos) {
    assert(top && node->id==++saved && &table==indexTable && assigned>=saved);
    assert(pos.X==11.0f && pos.Y==-3.0f);
    write(&f,0,&node->id,4,0);
}
template<class T> T& at(void* p,int i){return *reinterpret_cast<T*>(static_cast<unsigned char*>(p)+i);}
void range(Vector& v,void* first,void* last){v.first=first;v.last=v.limit=last;}
}
int main() {
    // Instantiate the ordinary STLport insertion body in the fixture.
    Table probe;
    probe.insert(std::make_pair(CNavQuadTree::GetBlockedNode(),0));
    assert(probe.size()==1);
    void* io[8]={0}; io[4]=write; io[5]=seek; io[7]=tell;
    void* slots[22]={0}; slots[20]=addIndex; slots[21]=saveNode;
    int cases=0;
    for(int base=0;base<6;++base) for(int layers=0;layers<=3;++layers)
    for(int nr=0;nr<4;++nr) for(int np=0;np<=5;++np) for(int width=0;width<4;++width) {
        Storage mem={0}; Layer data[3]={0}; Point points[5];
        Link region[4]; Node nodes[9]; Node* refs[9];
        at<float>(&mem,7)=11.0f; at<float>(&mem,11)=-3.0f;
        at<float>(&mem,16)=float(32*(width+1)); at<float>(&mem,20)=float(32*(layers+1));
        range(at<Vector>(&mem,28),data,data+layers);
        range(at<Vector>(&mem,80),points,points+np);
        for(int j=0;j<np;++j) {points[j].x=11.0f-j; points[j].y=2.0f*j; points[j].layer=j%3;}
        for(int j=0;j<=nr;++j){region[j].next=&region[(j+1)%(nr+1)];region[j].prev=&region[(j+nr)%(nr+1)];}
        at<Link*>(&mem,116)=region;
        for(int j=0;j<layers*width;++j){refs[j]=nodes+j;nodes[j].ops=slots;nodes[j].id=j+1;}
        for(int j=0;j<layers;++j)range(data[j].nodes,refs+j*width,refs+(j+1)*width);
        memset(destination.bytes,0x5a,sizeof(destination.bytes));
        destination.ops=io;destination.seeks=0;destination.cursor=base;
        assigned=saved=0;indexTable=0;
        reinterpret_cast<CNavQuadTree*>(&mem)->SaveToFile(reinterpret_cast<CAFile&>(destination));
        unsigned char* out=destination.bytes+base;
        assert(assigned==layers*width && saved==assigned && destination.seeks==2);
        assert(at<long>(out,0)==destination.cursor && at<long>(out,4)==8);
        assert(at<float>(out,8)==float(32*(width+1)) && at<float>(out,12)==float(32*(layers+1)));
        assert(at<long>(out,16)==nr && at<long>(out,20)==np);
        int offset=24;
        for(int j=0;j<np;++j,offset+=12) {
            Point& p=at<Point>(out,offset);
            assert(p.x==-float(j) && p.y==j*2.0f+3.0f && p.layer==j%3);
        }
        assert(at<long>(out,offset)==layers && at<long>(out,offset+4)==assigned);
        offset+=8;
        for(int j=1;j<=saved;++j,offset+=4)assert(at<long>(out,offset)==j);
        assert(at<unsigned long>(out,offset)==0xacbdef12UL);
        assert(destination.cursor==base+offset+4 && out[offset+4]==0x5a && (!base || out[-1]==0x5a));
        ++cases;
    }
    printf("00a78b20_TEST PASS %d records\n",cases);
    return 0;
}

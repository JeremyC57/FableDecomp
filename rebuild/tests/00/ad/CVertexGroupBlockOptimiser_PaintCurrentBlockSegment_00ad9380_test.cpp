#include <stdio.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_INTERSECTION
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_MEMBERS
#define FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_PASS30
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CARRAY
#include "engine/CVertexGroupBlockOptimiser.h"

typedef std::_Rb_tree_node_base Base;
typedef std::pair<const unsigned long,long> Entry;
typedef std::_Rb_tree_node<Entry> Node;
// Each production object sees an original three-word map. Build balanced nodes
// from sorted group keys, independent of its iterator traversal.
CVertexGroupBlock::CVertexGroupBlock() {}
CVertexGroupBlock::~CVertexGroupBlock() {}

static Base* attach(Node* nodes, Base* parent, int first, int last)
{
    if (first>=last) return 0;
    int middle=(first+last)/2;
    Node* node=&nodes[middle];
    node->_M_parent=parent;
    node->_M_left=attach(nodes,node,first,middle);
    node->_M_right=attach(nodes,node,middle+1,last);
    return node;
}
static void load(CVertexGroupBlock& block, Base& header, Node* storage,unsigned mask)
{
    static const unsigned long keys[]={0,1,7,100,0x7fffffffUL,0x80000000UL,0xffffffffUL};
    int n=0;
    for (int i=0;i<7;++i) if(mask&(1u<<i)) {
        storage[n]._M_value_field.~Entry();
        new (&storage[n]._M_value_field) Entry(keys[i],i*31+1);
        ++n;
    }
    header._M_parent=attach(storage,&header,0,n);
    header._M_left=n ? &storage[0] : &header;
    header._M_right=n ? &storage[n-1] : &header;
    Base* map_header=&header;
    memcpy(reinterpret_cast<unsigned char*>(&block)+12,&map_header,sizeof(map_header));
}

// The fixture's adapter enters the real private recursive production routine.
void CVertexGroupBlockOptimiser::Process(CVertexGroupBlockList&,bool) { PaintCurrentBlockSegment(0); }
static CVertexGroupBlock* inputBlocks;
static unsigned sets[4], segmentSet;
static Base segmentHeader;
static Node segmentNodes[7];
void CVertexGroupBlock::AddGroupsFrom(const CVertexGroupBlock& value)
{
    for (unsigned i=0;i<4;++i) if (&value==&inputBlocks[i]) segmentSet|=sets[i];
    load(*this,segmentHeader,segmentNodes,segmentSet);
}
// Standalone stock-test provider. The grouped replay instead links the selected production object.
bool CVertexGroupBlock::SharesGroupWith(const CVertexGroupBlock& value) const
{
    for (unsigned i=0;i<4;++i)
        if (&value==&inputBlocks[i]) return (segmentSet&sets[i])!=0;
    return false;
}
static void setSpan(void* dest,void* first,void* end)
{
    void* layout[3]={first,end,end};
    memcpy(dest,layout,sizeof(layout));
}
int main()
{
    CVertexGroupBlockOptimiser optimiser;
    CVertexGroupBlockList dummy;
    CVertexGroupBlock input[4],segment;
    Node nodes[4][7]; Base header[4];
    sets[0]=1;sets[1]=16;sets[2]=3;sets[3]=6;segmentSet=0;
    inputBlocks=input;
    for (int i=0;i<4;++i) load(input[i],header[i],nodes[i],sets[i]);
    load(segment,segmentHeader,segmentNodes,0);
    bool remaining[]={true,true,true,true};
    long components[]={-1,-1,-1,-1};unsigned long component=7;
    unsigned char* self=reinterpret_cast<unsigned char*>(&optimiser);
    setSpan(self,input,input+4);setSpan(self+24,remaining,remaining+4);
    setSpan(self+36,&segment,&segment+1);setSpan(self+48,components,components+4);
    memcpy(self+60,&component,sizeof(component));
    optimiser.Process(dummy,false);
    bool passed=components[0]==7&&components[1]==-1&&components[2]==7&&components[3]==7&&segmentSet==7;
    setSpan(self,0,0);setSpan(self+24,0,0);setSpan(self+36,0,0);setSpan(self+48,0,0);
    Base* nil=0;
    for(int i=0;i<4;++i) memcpy(reinterpret_cast<unsigned char*>(&input[i])+12,&nil,sizeof(nil));
    memcpy(reinterpret_cast<unsigned char*>(&segment)+12,&nil,sizeof(nil));
    if (!passed) return 1;
    printf("00ad9380_TEST PASS recursively connected component 0,2,3; disconnected 1\n");
    return 0;
}

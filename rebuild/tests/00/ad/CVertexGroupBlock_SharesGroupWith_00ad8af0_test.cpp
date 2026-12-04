#include <stdio.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_INTERSECTION
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_MEMBERS
#include "engine/CVertexGroupBlock.h"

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
int main()
{
    Node na[7],nb[7];
    Base ha,hb;
    CVertexGroupBlock a,b;
    for (unsigned i=0;i<128;++i) {
        load(a,ha,na,i);
        for(unsigned j=0;j<128;++j) {
            load(b,hb,nb,j);
            if(a.SharesGroupWith(b)!=((i&j)!=0)) return 1;
        }
    }
    // The test owns its stack sentinels.
    Base* nil=0; memcpy(reinterpret_cast<unsigned char*>(&a)+12,&nil,sizeof(nil));
    memcpy(reinterpret_cast<unsigned char*>(&b)+12,&nil,sizeof(nil));
    printf("00ad8af0_TEST PASS 16384 independently generated set pairs\n");
    return 0;
}
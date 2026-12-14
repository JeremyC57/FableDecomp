#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE_REGION
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_C2DVECTOR
#include "engine/CNavNavigableLeafNode.h"

int main()
{
    union { unsigned long align; unsigned char bytes[sizeof(CNavNavigableLeafNode)]; } node;
    unsigned long regions[32];
    CNavNavigableLeafNode* leaf=reinterpret_cast<CNavNavigableLeafNode*>(&node);
    assert(sizeof node>=20);
    for (unsigned i=0;i<4096;++i) {
        memset(&node,i&255,sizeof node);
        CNavRegion* region=i%7 ? reinterpret_cast<CNavRegion*>(&regions[i%32]) : 0;
        memcpy(node.bytes+16,&region,sizeof region);
        unsigned char before[sizeof node];
        memcpy(before,&node,sizeof node);
        assert(leaf->CNavNavigableLeafNode::GetRegion()==region);
        assert(!memcmp(before,&node,sizeof node));
    }
    puts("00a75a80_TEST PASS 4096 leaves");
    return 0;
}

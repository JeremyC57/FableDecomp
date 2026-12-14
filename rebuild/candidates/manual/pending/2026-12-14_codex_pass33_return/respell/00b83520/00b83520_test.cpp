#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <string.h>
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_MAP
#include "engine/C3DVector.h"
#include "engine/CArray.h"
#include "stlport/fable_map.h"

typedef std::pair<const unsigned long, CArray<C3DVector> > BoneEntry;
typedef std::_Rb_tree<unsigned long, BoneEntry, std::_Select1st<BoneEntry>,
                     std::less<unsigned long>, std::allocator<BoneEntry> > BoneTree;

static unsigned long header[4], nodes[31][8], tree[3];
static unsigned long addr(void* p) { return reinterpret_cast<unsigned long>(p); }
static unsigned long branch(int lo, int hi, unsigned long parent)
{
    if (lo==hi) return 0;
    int mid=(lo+hi)/2;
    unsigned long* node=nodes[mid];
    node[1]=parent;
    node[2]=branch(lo,mid,addr(node));
    node[3]=branch(mid+1,hi,addr(node));
    node[4]=unsigned(mid)*0x08000000ul+3;
    return addr(node);
}
int main()
{
    tree[0]=addr(header);
    BoneTree& subject=*reinterpret_cast<BoneTree*>(tree);
    unsigned cases=0;
    for (int count=0;count<=31;++count) {
        header[1]=branch(0,count,addr(header));
        for (int i=0;i<32;++i) for (int offset=-3;offset<5;++offset) {
            const unsigned long key=unsigned(i)*0x08000000ul+3+offset;
            BoneTree::iterator result=subject.find(key);
            void* got=0;
            memcpy(&got,&result,sizeof(got));
            assert(got==(i<count && offset==0?nodes[i]:header));
            ++cases;
        }
    }
    printf("00b83520_TEST PASS %u tree lookups\n",cases);
    return 0;
}

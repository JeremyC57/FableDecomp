#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>
#include <new>
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/PKCFrallocStatic.h"
#include "engine/CString.h"
typedef PKCFrallocStatic<PKCTRRedblackNode> Pool;
typedef PKCTRRedblackNode Node;
template<> inline Pool::PKCFrallocStatic(unsigned long capacity)
    : m_count(capacity), AvailableCount(0), WriteIndex(0), m_pData(0), FreeList(0) {}
template<> inline Pool::~PKCFrallocStatic() throw() {}
template<> inline void Pool::Return(Node*) { abort(); }
template<> inline long Pool::GetReadIndex() const {
    return (WriteIndex + m_count - AvailableCount) % m_count;
}
int main() {
    Node storage[32];
    Node* ring[32];
    for (int i=0;i<32;++i) ring[i]=storage+i;
    unsigned cases=0;
    for (int n=1;n<=32;++n) {
        Pool p(n);
        p.FreeList=ring;
        for (int w=0;w<n;++w) {
            for (int c=0;c<=n;++c) {
                p.AvailableCount=c;
                p.WriteIndex=w;
                int first=w-c;
                if (first<0) first+=n;
                if (p.GetReadIndex()!=first) return 4;
                if (p.Take()!=(c ? storage+first : 0)) return 1;
                if (p.AvailableCount!=(c ? c-1 : 0)) return 2;
                if (p.WriteIndex!=w) return 3;
                ++cases;
            }
        }
    }
    printf("00c23dd0" "_TEST PASS (%u cases)\n",cases);
    return 0;
}

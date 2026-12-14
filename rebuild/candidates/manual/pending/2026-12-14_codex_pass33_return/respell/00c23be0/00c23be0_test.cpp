#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>
#include <new>
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCFrallocStatic.h"
#include "engine/CString.h"
typedef PKCFrallocStatic<CSoundEvent> Pool;
typedef CSoundEvent Node;
template<> inline Pool::PKCFrallocStatic(unsigned long capacity)
    : m_count(capacity), AvailableCount(0), WriteIndex(0), m_pData(0), FreeList(0) {}
template<> inline Pool::~PKCFrallocStatic() {}
template<> inline void Pool::Return(Node*) { abort(); }
#ifndef FABLE_TEST_REAL_INDEX
template<> inline long Pool::GetReadIndex() const {
    return (WriteIndex + m_count - AvailableCount) % m_count;
}
#endif
int main() {
    union Storage { long align; unsigned char data[sizeof(Node)]; } storage[32];
    Node* ring[32];
    for (int i=0;i<32;++i) ring[i]=reinterpret_cast<Node*>(storage+i);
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
                if (p.Take()!=(c ? ring[first] : 0)) return 1;
                if (p.AvailableCount!=(c ? c-1 : 0)) return 2;
                if (p.WriteIndex!=w) return 3;
                ++cases;
            }
        }
    }
    printf("00c23be0" "_TEST PASS (%u cases)\n",cases);
    return 0;
}

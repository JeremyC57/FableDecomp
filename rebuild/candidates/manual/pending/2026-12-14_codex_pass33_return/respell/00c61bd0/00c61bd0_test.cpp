#include <stdio.h>
#include <assert.h>
#include <new>
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_AMBIENT_LISTS_PASS33
#include "libpk/PKCTRRedblackTree.h"

#ifndef FABLE_TEST_ARRAY_OWNER
inline CPKArray::CPKArray(unsigned long capacity)
    : m_capacity(capacity), m_pData(new unsigned long[capacity]), m_count(0) {}
#endif
int main()
{
    for (unsigned long i=0;i<4096;++i) {
        CPKArray a(i);
        assert(a.m_count==0 && a.m_capacity==i);
        if (i) a.m_pData[i-1]=i;
    }
    puts("00c61bd0_TEST PASS 4096 array lifetimes");
    return 0;
}

#define FABLE_POINTER_NATIVE
#define FABLE_TEST_LINK_SUBJECT
#include "rebuild_abi.h"
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#include "engine/CBaseObjectPointer.h"
#include <stdio.h>
#include <assert.h>
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#ifndef FABLE_POINTER_NATIVE
#define FABLE_RETAIL_STLP_POP_HEAP_AUX_PASS22
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_MINION_HEAP_ORIGINAL_ABI_PASS31
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#endif

#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CVectorMap.h"

typedef CIntelligentPointer<CThing> Handle;
typedef std::pair<long, Handle> Entry;
typedef CKeyPairCompareLess<long, Handle> Compare;

namespace std {
template<class I,class T,class C> void FABLE_FASTCALL __partial_sort(I,I,I,T*,C);
}
#ifndef FABLE_POINTER_NATIVE
template void FABLE_FASTCALL std::__make_heap(Entry*, Entry*, Compare, Entry*, int*);
template void FABLE_FASTCALL std::__pop_heap(Entry*, Entry*, Entry*, Entry, Compare, int*);
template void FABLE_FASTCALL std::sort_heap(Entry*, Entry*, Compare);
#endif
struct Object { unsigned long alignment; CBaseObjectPointer* record; };
#ifndef FABLE_POINTER_NATIVE
inline CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
inline CBaseIntelligentPointer::~CBaseIntelligentPointer() { if (PData) --PData->refcount; }
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const
{
    return PData ? PData->object : 0;
}
inline void CBaseIntelligentPointer::SetPItem(CBaseObject* item)
{
    if (PData) --PData->refcount;
    PData=item ? reinterpret_cast<Object*>(item)->record : 0;
    if (PData) ++PData->refcount;
}
#endif

// Rank the keys independently and track object identities separately.
// Duplicate keys have no stable order. The range must still be a permutation.
int run006a3bf0()
{
    assert(sizeof(Entry)==12);
    unsigned seed=179;
    for(unsigned trial=0;trial<8192;++trial) {
        Object objects[16];
        CBaseObjectPointer records[16];
        long keys[16], sorted[16];
        int positions[16],i,j;
        int n=1+int(trial%16);
        for(i=0;i<n;++i) {
            seed=seed*1664525UL+1013904223UL;
            keys[i]=(trial&16) ? long(seed%5)-2 : long(seed);
            if((trial&127)==0) keys[i]=0;
            if((trial&127)==1) keys[i]=i ? 2147483647L : (-2147483647L-1);
            objects[i].record=records+i;
            records[i].object=reinterpret_cast<CBaseObject*>(objects+i);
            records[i].refcount=3;
            for(j=i;j>0 && sorted[j-1]>keys[i];--j) {
                sorted[j]=sorted[j-1];
                positions[j]=positions[j-1];
            }
            sorted[j]=keys[i];
            positions[j]=i;
        }
        {
            Entry items[16];
            for(i=0;i<n;++i) {
                int k=i;
                items[i].first=keys[k];
                items[i].second.SetPItem(records[k].object);
            }
            int take=1+int((trial/16)%n);
            std::__partial_sort(items,items+take,items+n,(Entry*)0,Compare());
            unsigned used=0;
            for(i=0;i<n;++i) {
                CBaseObject* obj=items[i].second.GetPItem();
                for(j=0;j<n && obj!=records[j].object;++j) {}
                assert(j<n && items[i].first==keys[j]);
                assert(!(used&(1U<<j)));
                used|=1U<<j;
                assert(records[j].refcount==4);
                if(i<take) assert(items[i].first==sorted[i]);
            }
        }
        for(i=0;i<n;++i) assert(records[i].refcount==3);
    }
    puts("006a3bf0_TEST PASS 8192 heap, permutation and ownership cases");
    return 0;
}

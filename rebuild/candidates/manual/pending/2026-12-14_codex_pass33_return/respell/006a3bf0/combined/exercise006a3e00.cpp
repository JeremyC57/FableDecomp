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
template<class I,class T,class D,class C> void FABLE_FASTCALL __introsort_loop(I,I,T*,D,C);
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
int run006a3e00()
{
    assert(sizeof(Entry)==12);
    unsigned seed=179;
    for(unsigned trial=0;trial<8192;++trial) {
        Object objects[64];
        CBaseObjectPointer records[64];
        long keys[64], sorted[64];
        int positions[64],i,j;
        int n=17+int(trial%48);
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
            Entry items[64];
            for(i=0;i<n;++i) {
                int k=i;
                items[i].first=keys[k];
                items[i].second.SetPItem(records[k].object);
            }
            int depth=int((trial/48)%3);
            std::__introsort_loop(items,items+n,(Entry*)0,depth,Compare());
            bool used[64]={false};
            for(i=0;i<n;++i) {
                CBaseObject* obj=items[i].second.GetPItem();
                for(j=0;j<n && obj!=records[j].object;++j) {}
                assert(j<n && items[i].first==keys[j]);
                assert(!used[j]);
                used[j]=true;
                assert(records[j].refcount==4);
                if(!depth) assert(items[i].first==sorted[i]);
                for(int k=0;k+16<=i;++k) assert(items[k].first<=items[i].first);
            }
        }
        for(i=0;i<n;++i) assert(records[i].refcount==3);
    }
    puts("006a3e00_TEST PASS 8192 introsort boundaries, permutation and ownership cases");
    return 0;
}

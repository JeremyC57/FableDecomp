#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_MINION_HEAP_ORIGINAL_ABI_PASS31
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_AI_SPEECH_COPY_INLINE_PASS29
#include "fable_compiler.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThing;
typedef CIntelligentPointer<const CThing> ConstThingPointer;
typedef bool (FABLE_FASTCALL* ConstThingCompare)(ConstThingPointer, ConstThingPointer);
namespace std { template<> void FABLE_FASTCALL __adjust_heap(ConstThingPointer*, int, int, ConstThingPointer, ConstThingCompare); }
#include <stdio.h>
#include <stdlib.h>

static unsigned cells[24], references[24], births, deaths;
static int index_of(CBaseObject* item) {
    if(!item) return -1;
    unsigned* cell=reinterpret_cast<unsigned*>(item);
    if(cell<cells || cell>=cells+24) abort();
    return int(cell-cells);
}
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) { ++births; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) {
    int from=index_of(GetPItem()), to=index_of(item);
    if (from>=0 && references[from]--==0) abort();
    if (to>=0) ++references[to];
    PData=reinterpret_cast<CBaseObjectPointer*>(item);
}
CBaseIntelligentPointer::~CBaseIntelligentPointer() { SetPItem(0); ++deaths; }
static bool FABLE_FASTCALL ascending(ConstThingPointer a,ConstThingPointer b) {return cells[index_of(a.GetPItem())]<cells[index_of(b.GetPItem())];}
static bool FABLE_FASTCALL descending(ConstThingPointer a,ConstThingPointer b) {return cells[index_of(a.GetPItem())]>cells[index_of(b.GetPItem())];}
static int check(unsigned n,unsigned m,unsigned seed,bool desc) {
    ConstThingPointer items[24];
    unsigned reference[24], seen[24]={0};
    for(unsigned i=0;i<n;++i) {
        seed=1664525u*seed+1013904223u;
        cells[i]=reference[i]=(seed>>16)%9;
        items[i].SetPItem(reinterpret_cast<CBaseObject*>(cells+i));
    }
    if(n>1) {
        ConstThingCompare order=desc?&descending:&ascending;
        std::__make_heap(items,items+n,order,static_cast<ConstThingPointer*>(0),static_cast<int*>(0));
        unsigned previous=cells[index_of(items[0].GetPItem())];
        std::__pop_heap(items,items+n-1,items+n-1,ConstThingPointer(items[n-1]),order,static_cast<int*>(0));
        if(cells[index_of(items[n-1].GetPItem())]!=previous)return 4;
    }
    std::__partial_sort(items,items+m,items+n,static_cast<ConstThingPointer*>(0),desc?&descending:&ascending);
    for(unsigned i=0;i<n;++i) {
        for(unsigned j=i+1;j<n;++j) if(desc?reference[j]>reference[i]:reference[j]<reference[i]) {
            unsigned tmp=reference[j];reference[j]=reference[i];reference[i]=tmp;
        }
        int k=index_of(items[i].GetPItem());
        if(k<0 || unsigned(k)>=n || ++seen[k]!=1 || references[k]!=1) return 1;
        if(i<m && cells[k]!=reference[i]) return 2;
    }
    return 0;
}
int main() {
    unsigned cases=0;
    for(unsigned s=0;s<6;++s) for(unsigned n=0;n<=18;++n)
        for(unsigned m=0;m<=n;++m) for(int desc=0;desc<2;++desc) {
            int result=check(n,m,s,desc!=0);
            if(result || births!=deaths) return result?result:3;
            ++cases;
        }
    printf("00926850_TEST PASS %u cases\n",cases);
    return 0;
}

template void FABLE_FASTCALL std::__push_heap(ConstThingPointer*,int,int,ConstThingPointer,ConstThingCompare);

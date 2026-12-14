#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "engine/CBaseObjectPointer.h"
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_ARGPASSER
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/NScreenEffect_CScreenEffectPriorityStack.h"


typedef NScreenEffect::CScreenEffectPriorityStack Stack;
typedef Stack::CThingGraphicArgPasser Entry;
typedef Stack::ThingGraphicArgPassers Entries;
template<class T> union Image {
    double align;
    unsigned char data[sizeof(T)];
    T* ptr() { return reinterpret_cast<T*>(data); }
};
static CBaseObjectPointer*& record(void* thing) {
    return *reinterpret_cast<CBaseObjectPointer**>(static_cast<unsigned char*>(thing)+4);
}
#ifndef FABLE_TEST_REAL_POINTERS
inline CBaseIntelligentPointer::CBaseIntelligentPointer() { record(this)=0; }
inline CBaseIntelligentPointer::~CBaseIntelligentPointer() {
    if(record(this))--record(this)->refcount;
}
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    CBaseObjectPointer*& p=record(const_cast<CBaseIntelligentPointer*>(this));
    if(p && !p->object){--p->refcount; p=0;}
    return p?p->object:0;
}
inline void CBaseIntelligentPointer::SetPItem(CBaseObject* object) {
    assert(!record(this));
    if(object){
        assert(record(object));
        record(this)=record(object);
        ++record(this)->refcount;
    }
}
#endif
static Image<CThing> things[4];
static CBaseObjectPointer nodes[4];
static void prepare(){
    assert(sizeof(Entry)==9);
    for(int i=0;i<4;++i){
        nodes[i].refcount=3;
        nodes[i].object=things[i].ptr();
        record(things[i].ptr())=nodes+i;
    }
}

int main(){
    int cases=0;
    for(int seed=0;seed<2048;++seed) {
        prepare();
        {
            Entries entries;
            int length=seed%24;
            CThing* expected[24];
            bool bypass[24];
            for(int i=0;i<length;++i){
                bool alias=i && ((seed+i)%5==0);
                if(alias){
                    int j=seed%i;
                    expected[i]=expected[j];
                    bypass[i]=bypass[j];
                    entries.push_back(entries[j]);
                } else {
                    int index=(seed+i*3)%5;
                    expected[i]=index<4?things[index].ptr():0;
                    bypass[i]=((seed>>(i%11))&1)!=0;
                    Entry x(expected[i],bypass[i]);
                    if(index<4 && (seed+i)%13==0){
                        int k=index;
                        nodes[k].object=0;
                        expected[i]=0;
                        unsigned shares=nodes[k].refcount;
                        entries.push_back(x);
                        assert(!record(&x.thing) && !record(&entries[i].thing));
                        nodes[k].object=things[k].ptr();
                        for(int r=0;r<i;++r)
                            if(expected[r]==things[k].ptr() && !record(&entries[r].thing))expected[r]=0;
                        assert(nodes[k].refcount<shares);
                    } else entries.push_back(x);
                }
                assert(entries.size()==static_cast<unsigned>(i+1));
                unsigned long refs[4]={3,3,3,3};
                for(int t=0;t<=i;++t){
                    assert(entries[t].thing.Get()==expected[t] && entries[t].bypassSet==bypass[t]);
                    for(int u=0;u<4;++u)if(expected[t]==things[u].ptr())++refs[u];
                }
                for(int jx=0;jx<4;++jx)assert(nodes[jx].refcount==refs[jx]);
            }
            ++cases;
        }
        for(int k=0;k<4;++k)assert(nodes[k].refcount==3);
    }
    printf("006a3c70_TEST PASS %d vector histories\n",cases);
    return 0;
}

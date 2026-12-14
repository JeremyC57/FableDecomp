#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "engine/CBaseObjectPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#ifdef FABLE_TEST_REAL_POINTERS
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#endif
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_ENVIRONMENT
#define FABLE_RETAIL_CENVIRONMENT_SPELLEFFECTINTERPOLATOR
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_ARGPASSER
#define FABLE_RETAIL_CTCCARRYING_MEMBERS
#define FABLE_RETAIL_CTCCARRYING_REMOVETHING
#define FABLE_RETAIL_CTCCARRYING_GETALLCARRIEDTHINGS
#define FABLE_RETAIL_CTCCARRYING_SETBYPASSFILTER
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CTCCarrying.h"
#include "engine/CWorld.h"
#include "engine/CEnvironment.h"
#include "engine/CEnvironmentSpellEffectInterpolator.h"

#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"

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

static Image<CGameScriptInterface> game;
static Image<CScriptThing> script;
static Image<CTCCarrying> carrier;
static Image<CWorld> world;
static Image<CEnvironment> environment;
static Image<CEnvironmentSpellEffectInterpolator> interpolator;
static int calls, carried;
static void* expectedKey;
static CThing* FABLE_FASTCALL getThing(const CScriptThing* self,void*) {
    assert(self==script.ptr() && calls++==0);
    return things[0].ptr();
}
#ifdef FABLE_TEST_REAL_POINTERS
CWorld& CTCBase::GetWorld() const {
    assert(this==carrier.ptr() && calls==2);
    return *world.ptr();
}
void Stack::ScreenFilterSetFlags(const Entries& entries,void* key) {
    assert(static_cast<void*>(this)==interpolator.data+0x90);
#else
void CTCCarrying::SetAllCarriedThingsAsBypassFilter(void* key) {
    assert(this==carrier.ptr() && key==expectedKey && calls++==2);
}
void CEnvironmentSpellEffectInterpolator::ScreenFilterSetFlags(const Entries& entries,void* key) {
    assert(this==interpolator.ptr());
#endif
    assert(key==expectedKey && calls>=1 && calls<=2);
    bool first=calls++==1;
    assert(entries.size()==static_cast<unsigned>(first?1:carried));
    for(unsigned j=0;j<entries.size();++j){
        int id=first?0:j+1;
        assert(entries[j].thing.Get()==things[id].ptr() && entries[j].bypassSet);
        assert(nodes[id].refcount==4);
    }
}
static void put(unsigned char* data,unsigned offset,void* value){
    memcpy(data+offset,&value,sizeof(value));
}
int main(){
#ifndef FABLE_TEST_REAL_POINTERS
    { Entries entries; Entry x(0,false); entries.push_back(x); assert(entries.size()==1); }
#endif
    void* table[12]={0};
    table[11]=reinterpret_cast<void*>(&getThing);
    put(script.data,0,table);
    put(game.data,4,world.ptr());
    put(world.data,0x18,environment.ptr());
    put(environment.data,0x1964,interpolator.ptr());
    for(unsigned seed=0;seed<4096;++seed){
        prepare();
        calls=0;
        carried=(seed>>8)&3;
        expectedKey=seed%5?static_cast<void*>(things[1].data+seed%4):0;
        unsigned slots[9]={0};
        for(int i=0;i<carried;++i){
            slots[i*3]=i;
            slots[i*3+2]=reinterpret_cast<unsigned>(nodes+i+1);
        }
        memset(carrier.data,0,sizeof(carrier.data));
        put(carrier.data,0x0c,slots);
        put(carrier.data,0x10,slots+3*carried);
        put(carrier.data,0x14,slots+9);
        things[0].data[0x28]=static_cast<unsigned char>(seed);
        unsigned components[8][2]={0};
        int pos=(seed>>9)%8;
        for(int j=0;j<8;++j){
            components[j][0]=70-pos+j;
            components[j][1]=j==pos?reinterpret_cast<unsigned>(carrier.ptr()):0;
        }
        put(things[0].data,0x44,components);
        put(things[0].data,0x48,components+8);
        put(things[0].data,0x4c,components+8);
        game.ptr()->CGameScriptInterface::SetThingAndCarriedItemsNotAffectedByScreenFilter(*script.ptr(),expectedKey);
        assert(calls==((seed&0x40)?3:2));
        for(int k=0;k<4;++k)assert(nodes[k].refcount==3);
#ifdef FABLE_TEST_REAL_POINTERS
        assert(carrier.data[0x1c]==((seed&0x40)?1:0));
        if(seed&0x40)assert(*reinterpret_cast<void**>(carrier.data+0x20)==expectedKey);
#endif
    }
    puts("008a99f0_TEST PASS 4096 filter and carrying cases");
    return 0;
}

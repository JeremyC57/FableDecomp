#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#include "engine/CBaseObjectPointer.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#ifdef FABLE_TEST_REAL_POINTERS
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#endif
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_PEEKCLASSLIST
#define FABLE_RETAIL_THING_IN_REGION_PASS33
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingSearchTools.h"
typedef CIntelligentPointer<CThing> Pointer;
template<class T> union Image {
    double align;
    unsigned char data[sizeof(T)];
    T* ptr() { return reinterpret_cast<T*>(data); }
};
static CBaseObjectPointer*& record(void* thing) {
    return *reinterpret_cast<CBaseObjectPointer**>(static_cast<unsigned char*>(thing)+4);
}
#ifndef FABLE_TEST_REAL_POINTERS
CBaseIntelligentPointer::CBaseIntelligentPointer() { record(this)=0; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() {
    if(record(this))--record(this)->refcount;
}
CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    CBaseObjectPointer*& p=record(const_cast<CBaseIntelligentPointer*>(this));
    if(p && !p->object){--p->refcount; p=0;}
    return p?p->object:0;
}
void CBaseIntelligentPointer::SetPItem(CBaseObject* object) {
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
    assert(sizeof(Pointer)==8);
    for(int i=0;i<4;++i){
        nodes[i].refcount=3;
        nodes[i].object=things[i].ptr();
        record(things[i].ptr())=nodes+i;
    }
}

static void put(unsigned char* p,int n,void* value){
    memcpy(p+n,&value,4);
}
typedef std::list<Pointer> Handles;
struct Link {
    Link* next;
    Link* previous;
    unsigned words[2];
    Pointer& item(){return *reinterpret_cast<Pointer*>(words);}
};
static void empty(Link& head,Handles* values){
    head.next=head.previous=&head;
    memcpy(values,&head.next,4);
}
static void release(Link& head){
    while(head.next!=&head){
        Link* p=head.next;
        head.next=p->next;
        p->item().~Pointer();
        free(p);
    }
}


#ifndef FABLE_TEST_REAL_POINTERS
template void std::list<Pointer>::push_back(const Pointer&);
#endif
static void validate(Link& head,const unsigned* ids,unsigned count){
    Link* last=&head;
    unsigned refs[4]={3,3,3,3};
    for(unsigned i=0;i<count;++i){
        Link* cur=last->next;
        assert(cur!=&head && cur->previous==last);
        assert(cur->item().Get()==things[ids[i]].ptr());
        ++refs[ids[i]];
        last=cur;
    }
    assert(last->next==&head && head.previous==last);
    for(unsigned i=0;i<4;++i)assert(nodes[i].refcount==refs[i]);
}

typedef CFilter_Bind2<CThingFilter_HasTC,CThingFilter_InRegion> RegionFilter;
static unsigned world[0xd8/4], regions[4][0x58/4], manager[10];
static unsigned links[5][3];
static long maps[3]={-7,2,11};
static unsigned chosen;
#ifndef FABLE_TEST_REAL_POINTERS
const std::list<CClass*>& CThingSearchTools::PeekClassList()const{
    return *reinterpret_cast<std::list<CClass*>*>(manager+6);
}
bool CThingFilter_HasTC::operator()(const CThing& thing)const{
    assert(Type==ETCInterfaceType(99));
    return (reinterpret_cast<const unsigned char*>(&thing)[0x2c]&8)!=0;
}
bool CThingFilter_InRegion::operator()(const CThing& thing)const{
    assert(&WorldMap==reinterpret_cast<CWorldMap*>(world));
    assert(RegionID==long(chosen+1));
    short map;
    memcpy(&map,reinterpret_cast<const unsigned char*>(&thing)+0x8e,2);
    return map==maps[chosen];
}
#endif
int main(){
    Image<CThingSearchTools> tools;
    put(tools.data,8,manager);
    manager[6]=reinterpret_cast<unsigned>(links);
    world[11]=reinterpret_cast<unsigned>(regions);
    world[12]=world[13]=reinterpret_cast<unsigned>(regions+4);
    for(unsigned i=1;i<4;++i){
        regions[i][0]=reinterpret_cast<unsigned>(maps+i-1);
        regions[i][1]=regions[i][2]=reinterpret_cast<unsigned>(maps+i);
    }
    for(unsigned trial=0;trial<4096;++trial){
        prepare();
        unsigned n=trial%5;
        chosen=(trial/5)%3;
        for(unsigned i=0;i<=n;++i){
            links[i][0]=reinterpret_cast<unsigned>(links+(i==n?0:i+1));
            links[i][1]=reinterpret_cast<unsigned>(links+(i?i-1:n));
        }
        Handles out;
        out.push_back(things[3].ptr());
        unsigned ids[5]={3};
        unsigned count=1;
        for(unsigned i=0;i<n;++i){
            unsigned char* data=things[i].data;
            unsigned flags=(trial*13+i*29)%64;
            bool has=(trial&(32<<i))!=0;
            short map=short(maps[(trial/11+i)%3]);
            memcpy(data+0x8e,&map,2);
            data[0x91]=static_cast<unsigned char>(flags);
            data[0x2c]=has?8:0;
            links[i+1][2]=reinterpret_cast<unsigned>(data);
            if((flags&45)==12 && has && map==maps[chosen])ids[count++]=i;
        }
        CThingFilter_HasTC type(ETCInterfaceType(99));
        CThingFilter_InRegion zone(*reinterpret_cast<CWorldMap*>(world),long(chosen+1));
        typedef CFilter_Bind2<CThingFilter_HasTC,CThingFilter_InRegion> Both;
        Both filter(type,zone);
        tools.ptr()->GetAllThings<CThing,Handles,Both>(filter,out);
        Link* head;
        memcpy(&head,&out,4);
        validate(*head,ids,count);
        out.clear();
        for(int i=0;i<4;++i)assert(nodes[i].refcount==3);
    }
    puts("007ea040_TEST PASS 4096 class scans");
    return 0;
}

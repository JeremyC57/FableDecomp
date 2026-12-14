#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "engine/CBaseObjectPointer.h"
#include <new>
#include <stdlib.h>
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#define FABLE_RETAIL_VILLAGE_ADD_TORCH_PASS33
#include "engine/CTCVillage.h"
#include "engine/CThing.h"
#include "engine/CTCVillageMember.h"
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
#ifndef FABLE_TEST_REAL_POINTERS
template<> inline CIntelligentPointer<CThing>::CIntelligentPointer(CThing* p){
    SetPItem(p);
}
#endif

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

static Image<CTCVillage> village;
static Image<CTCVillageMember> member;
static Link head;
static Handles* torches;
#ifndef FABLE_TEST_REAL_POINTERS
static int calls;
static bool found;
template<> inline void Handles::push_back(const Pointer& p){
    if(!torches)return;
    assert(this==torches && p.Get()==things[0].ptr() && calls++==0);
    assert(nodes[0].refcount==4);
}
inline void CTCVillageMember::SetPVillage(CTCVillage* v){
    assert(this==(found?member.ptr():0) && v==village.ptr() && calls++==1);
    assert(nodes[0].refcount==4);
}
#endif
int main(){
    prepare();
    { Pointer check(things[0].ptr()); assert(check.Get()==things[0].ptr()); }
    assert(nodes[0].refcount==3);
    torches=reinterpret_cast<Handles*>(village.data+0x30);
    put(village.data,4,things[1].ptr());
    put(member.data,4,things[0].ptr());
#ifndef FABLE_TEST_REAL_POINTERS
    assert(&Handles::push_back && &CTCVillageMember::SetPVillage);
#endif
    for(unsigned seed=0;seed<4096;++seed){
        prepare();
        empty(head,torches);
        unsigned char* data=things[0].data;
        data[0x10]=static_cast<unsigned char>((seed>>7)%4);
        unsigned char flags=static_cast<unsigned char>(seed);
        data[0x92]=flags;
        unsigned components[8][2]={0};
        unsigned pos=(seed>>2)%8;
        for(unsigned j=0;j<8;++j){
            components[j][0]=35-pos+j;
            components[j][1]=j==pos?reinterpret_cast<unsigned>(member.ptr()):0;
        }
        put(data,0x44,components);
        put(data,0x48,components+8);
        put(data,0x4c,components+8);
#ifdef FABLE_TEST_REAL_POINTERS
        Pointer* loaded=new(member.data+0x10) Pointer(seed&1?things[2].ptr():0);
        data[0x24]=static_cast<unsigned char>(seed|8);
#else
        found=(seed&8)!=0;
        data[0x24]=flags;
        calls=0;
#endif
        village.ptr()->AddTorchToVillage(*things[0].ptr());
#ifdef FABLE_TEST_REAL_POINTERS
        assert(head.next==head.previous && head.next!=&head);
        assert(head.next->previous==&head && head.next->next==&head);
        assert(head.next->item().Get()==things[0].ptr() && loaded->Get()==things[1].ptr());
        assert(nodes[0].refcount==4 && nodes[1].refcount==4 && nodes[2].refcount==3);
        assert(data[0x92]==(data[0x10]==1?(flags|0x30):flags));
        release(head);
        loaded->~Pointer();
#else
        assert(calls==2);
#endif
        for(int k=0;k<4;++k)assert(nodes[k].refcount==3);
    }
    puts("006592e2_TEST PASS 4096 village torch cases");
    return 0;
}

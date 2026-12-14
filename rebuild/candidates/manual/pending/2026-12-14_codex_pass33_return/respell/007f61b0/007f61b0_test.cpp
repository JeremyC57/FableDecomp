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
#define FABLE_RETAIL_CTCTARGETINGAI_ATTACK
#include "engine/CThing.h"
#include "engine/CTargetingDef.h"
#include "engine/CTCTargetingAI.h"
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

#ifndef FABLE_TEST_REAL_POINTERS
static CThing* queried;
static bool allowed;
bool CTCTargetingAI::IsThingValidTarget(const CThing& thing) const{
    assert(&thing==queried);
    queried=0;
    return allowed;
}
#endif
int main(){
    Image<CTCTargetingAI> subject;
    for(unsigned seed=0;seed<4096;++seed){
        prepare();
        memset(subject.data,0xa5,sizeof(subject.data));
        Link head;
        empty(head,reinterpret_cast<Handles*>(subject.data+0x48));
        unsigned ids[4], count=0, mask=0;
        for(unsigned j=0;j<12;++j){
            unsigned id=((seed>>(2*(j%6)))+j)%4;
            bool add=!(mask&(1<<id));
#ifndef FABLE_TEST_REAL_POINTERS
            queried=things[id].ptr();
            allowed=add;
#endif
            subject.ptr()->AddThingToNotAttack(*things[id].ptr());
#ifndef FABLE_TEST_REAL_POINTERS
            assert(!queried);
#endif
            if(add){mask|=1<<id;ids[count++]=id;}
            validate(head,ids,count);
        }
        for(int i=0;i<0x48;++i)assert(subject.data[i]==0xa5);
        release(head);
        for(int i=0;i<4;++i)assert(nodes[i].refcount==3);
    }
    puts("007f61b0_TEST PASS 4096 filtered histories");
    return 0;
}

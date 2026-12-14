#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "engine/CBaseObjectPointer.h"
#include <new>
#include <stdlib.h>
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_STLP_LIST
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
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

int main(){
    Image<Handles> list;
    Link head;
    for(unsigned seed=0;seed<2048;++seed){
        prepare();
        empty(head,list.ptr());
        unsigned length=seed%23;
        int chosen[24];
        unsigned refs[]={3,3,3,3};
        for(unsigned i=0;i<length;++i){
            int id=(seed*7+i)%5;
            if(i && (i+seed)%7==0){
                id=chosen[i-1];
                list.ptr()->push_back(head.previous->item());
            }else{
                Pointer source(id==4?0:things[id].ptr());
                bool expired=id!=4 && (i+seed)%11==0;
                if(expired)nodes[id].object=0;
                list.ptr()->push_back(source);
                if(expired){
                    assert(!record(&source) && !record(&head.previous->item()));
                    nodes[id].object=things[id].ptr();
                    id=4;
                }
            }
            chosen[i]=id;
            if(id!=4)++refs[id];
            Link* cur=&head;
            for(unsigned j=0;j<=i;++j){
                Link* next=cur->next;
                assert(next!=&head && next->previous==cur);
                assert(next->item().Get()==(chosen[j]==4?0:things[chosen[j]].ptr()));
                cur=next;
            }
            assert(cur->next==&head && head.previous==cur);
            for(int t=0;t<4;++t)assert(nodes[t].refcount==refs[t]);
        }
        release(head);
        for(int k=0;k<4;++k)assert(nodes[k].refcount==3);
    }
    puts("004ba4e0_TEST PASS 2048 list histories");
    return 0;
}

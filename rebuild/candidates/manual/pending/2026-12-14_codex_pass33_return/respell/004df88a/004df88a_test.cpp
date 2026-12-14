#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "engine/CBaseObjectPointer.h"
#include <new>
#include <stdlib.h>
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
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


typedef CIntelligentPointer<const CThing> Handle;
typedef std::vector<Handle> Handles;

int main(){
    assert(sizeof(Handles)==12);
    for(int seed=0;seed<4096;++seed){
        prepare();
        const int count=seed%29;
        int capacity=count+(seed%4);
        Handle* family=capacity ? static_cast<Handle*>(malloc(capacity*sizeof(Handle))) : 0;
        unsigned delta[4]={0,0,0,0};
        for(int i=0;i<count;++i){
            int index=(i+seed)%4;
            bool used=(i*17+seed)%3!=0;
            new(family+i) Handle();
            if(used){
                record(family+i)=nodes+index;
                ++nodes[index].refcount;
                ++delta[index];
                if(seed&256)nodes[index].object=0;
            }
        }
        for(int i=0;i<4;++i)assert(nodes[i].refcount==3+delta[i]);
        Handle* last=family?family+count:0;

        Image<Handles> memory;
        Handles* values=new(memory.data) Handles;
        Handle* pointers[3]={family,last,family?family+capacity:0};
        memcpy(values,pointers,sizeof(pointers));
        values->~Handles();

        for(int j=0;j<4;++j)assert(nodes[j].refcount==3);
    }
    puts("004df88a_TEST PASS 4096 occupied, expired and empty ranges");
    return 0;
}

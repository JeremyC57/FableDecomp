#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "engine/CBaseObjectPointer.h"
#include <new>
#include <stdlib.h>
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CVILLAGETASKCARRYCRATE
#include "engine/CThing.h"
#include "engine/CVillageTaskCarryCrate.h"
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
    if(record(this)){--record(this)->refcount;record(this)=0;}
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
typedef CVillageTaskCarryCrate Task;
int main(){
    Image<Task> object;
    for(int seed=0;seed<4096;++seed){
        prepare();
        int id=seed%4;
        unsigned char* b=object.data;
        memset(b,0xa5,sizeof(object.data));
        CIntelligentPointer<const CThing>* assignee=new(b+8) CIntelligentPointer<const CThing>((seed&4)?things[id].ptr():0);
        if(seed&8)nodes[id].object=0;

        bool empty=!(seed&4) || (seed&8)!=0;
        assert(object.ptr()->Task::IsTaskAvailable()==empty);
        assert(record(assignee)==(empty?0:&nodes[id]));
        assert(assignee->Get()==(empty?0:things[id].ptr()));
        assert(nodes[id].refcount==(empty?3:4));

        assert(b[7]==0xa5 && b[16]==0xa5);
        assignee->~CIntelligentPointer();
        for(int k=0;k<4;++k)assert(nodes[k].refcount==3);
    }
    puts("00861020_TEST PASS 4096 assignee cases");
    return 0;
}

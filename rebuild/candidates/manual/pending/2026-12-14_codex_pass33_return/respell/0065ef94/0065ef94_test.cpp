#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "engine/CBaseObjectPointer.h"
#include <new>
#include <stdlib.h>
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CVILLAGETASKCARRYCRATE
#define FABLE_RETAIL_CARRY_CRATE_CTOR_PASS33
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

static int constructed, destroyed, validated;
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
inline CBaseObject::CBaseObject():IntelligentPointer(0){++constructed;}
inline CBaseObject::~CBaseObject(){++destroyed;}
inline void CBaseObject::Validate() const{++validated;}
struct ObjectFixture: CBaseObject {};
typedef CVillageTaskCarryCrate Task;
#ifndef FABLE_TEST_REAL_POINTERS
inline EVillageTaskType Task::GetTaskType() const{return VILLAGE_TASK_CARRY_CRATES;}
inline bool Task::IsValid() const{return true;}
inline bool Task::IsTaskAvailable() const{return true;}
inline bool Task::IsThingInvolvedWithTask(const CThing&) const{return false;}
inline void Task::RemoveThingFromTask(const CThing&,bool& out){out=false;}
inline bool Task::IsCreatureAssignedToTask(const CThing&) const{return false;}
inline void Task::AssignCreatureToTask(const CThing&){}
#endif
static void validate(CVillageTaskBase* b){
    b->Validate();
    assert(b->GetTaskType()==VILLAGE_TASK_CARRY_CRATES);
}
int main(){
    prepare();
    { Pointer check(things[0].ptr()); assert(check.Get()==things[0].ptr()); }
    assert(nodes[0].refcount==3);
    {ObjectFixture probe; probe.Validate();}
    constructed=destroyed=validated=0;
    Image<Task> task;
    for(int seed=0;seed<4096;++seed){
        prepare();
        int j=seed%4;
        long priority=seed%3?-seed:seed;
        bool pickup=(seed&4)!=0;
        memset(task.data,0xa5,sizeof(task.data));
        Task* p=new(task.data) Task(*things[j].ptr(),pickup,priority);
        assert(p==task.ptr() && constructed==seed+1);
        assert(!record(p) && !record(task.data+8));
        assert(record(task.data+16)==nodes+j && nodes[j].refcount==4);
        assert(task.data[24]==static_cast<unsigned char>(pickup) && *reinterpret_cast<long*>(task.data+28)==priority);
        assert(*reinterpret_cast<void**>(task.data+8)!=*reinterpret_cast<void**>(task.data+16));
        validate(p);
#ifndef FABLE_TEST_REAL_POINTERS
        if(!seed){
            assert(p->Task::GetTaskType()==VILLAGE_TASK_CARRY_CRATES);
            assert(p->Task::IsValid() && p->Task::IsTaskAvailable());
            assert(!p->Task::IsThingInvolvedWithTask(*things[0].ptr()));
            bool removed=true;
            p->Task::RemoveThingFromTask(*things[0].ptr(),removed);
            assert(!removed && !p->Task::IsCreatureAssignedToTask(*things[0].ptr()));
            p->Task::AssignCreatureToTask(*things[0].ptr());
        }
#else
        unsigned char stack[32]={0};
        int count=seed%3;
        if(count)put(stack,16,nodes);
        if(count==2)put(stack,24,nodes+1);
        unsigned pair[2]={181,reinterpret_cast<unsigned>(stack)};
        put(things[j].data,0x44,pair);
        put(things[j].data,0x48,pair+2);
        put(things[j].data,0x4c,pair+2);
        things[j].data[0x36]=0x20;
        CVillageTaskBase* job=p;
        assert(job->IsValid()==(pickup?count>0:count<2));
        assert(job->IsTaskAvailable() && job->IsThingInvolvedWithTask(*things[j].ptr()));
        int next=(j+1)%4;
        job->AssignCreatureToTask(*things[next].ptr());
        assert(job->IsCreatureAssignedToTask(*things[next].ptr()) && !job->IsTaskAvailable());
        assert(!job->IsCreatureAssignedToTask(*things[j].ptr()));
        assert(job->IsThingInvolvedWithTask(*things[next].ptr()));
        bool removed=false;
        job->RemoveThingFromTask(*things[seed&16?next:j].ptr(),removed);
        assert(removed==!(seed&16));
        assert(job->IsTaskAvailable()!=removed);
        if(removed)assert(!job->IsValid());
#endif
        p->~Task();
        assert(validated==seed+1 && destroyed==seed+1);
        for(int k=0;k<4;++k)assert(nodes[k].refcount==3);
    }
    puts("0065ef94_TEST PASS 4096 crate tasks");
    return 0;
}

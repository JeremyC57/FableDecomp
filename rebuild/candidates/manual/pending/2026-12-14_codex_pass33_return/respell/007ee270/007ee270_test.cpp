#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "engine/CBaseObjectPointer.h"
#include <new>
#include <stdlib.h>
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_LEVELPERSISTENCE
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

static Image<CTCVillageMember> member;
static Image<CTCVillage> village;
static int calls;
static bool desired;
#ifndef FABLE_TEST_REAL_POINTERS
inline void CThing::SetAsGameStatePersisted(bool value){
    assert(this==things[0].ptr() && value==desired && !calls++);
}
#endif
int main(){
    put(member.data,4,things[0].ptr());
    put(village.data,4,things[1].ptr());
#ifndef FABLE_TEST_REAL_POINTERS
    things[0].ptr()->SetAsGameStatePersisted(false);
#endif
    for(unsigned k=0;k<4096;++k){
        prepare();
        calls=0;
        desired=(k&0x100)!=0;
        CThing* old=(k&0x200)?things[1].ptr():(k&0x400)?things[2].ptr():0;
        Pointer* p=new(member.data+16) Pointer(old);
        bool creature=(k&0x800)!=0;
        unsigned char flags=static_cast<unsigned char>(k);
        things[0].data[16]=static_cast<unsigned char>(creature?1:2);
        things[0].data[0x92]=flags;
        member.ptr()->SetPVillage(desired?village.ptr():0);
        assert(p->Get()==(desired?things[1].ptr():0));
        assert(nodes[1].refcount==(desired?4:3) && nodes[2].refcount==3);
#ifdef FABLE_TEST_REAL_POINTERS
        unsigned mask=0x30;
#else
        assert(calls==(creature?1:0));
        unsigned mask=0x10;
#endif
        assert(things[0].data[0x92]==(creature?((flags&~mask)|(desired?mask:0)):flags));
        p->~Pointer();
        for(int t=0;t<4;++t)assert(nodes[t].refcount==3);
    }
    puts("007ee270_TEST PASS 4096 village persistence combinations");
    return 0;
}

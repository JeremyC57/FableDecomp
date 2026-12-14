#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
#define FABLE_RETAIL_SHIELD_CTOR_PASS29
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCARRYABLEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#include "engine/CDefPointer.h"
#include "engine/CCarryableDef.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefinitionManager.h"
template<class T> union Image {
    double alignment;
    unsigned char bytes[sizeof(T)];
    T* get() { return reinterpret_cast<T*>(bytes); }
};
class Manager : public CDefinitionManager {
public:
    void warm() { GetPDefFromGlobalIndex(71); }
};
static Image<Manager> manager;
static Image<CCarryableDef> fresh,prior;
static Image<CThingBaseDef> receiver;
static CDefClassBase::CSubDefInfo info;
static unsigned lookupCount,fetchCount,live,droppedFresh,droppedPrior;
static bool found,available,reuse;
static long count(const CCarryableDef* def) {
    long n;
    memcpy(&n,reinterpret_cast<const unsigned char*>(def)+4,sizeof n);
    return n;
}
static void acquire(CCarryableDef* def) {
    long n=count(def)+1;
    memcpy(reinterpret_cast<unsigned char*>(def)+4,&n,sizeof n);
}
inline CCharString::CCharString(const char* name,long length)
    : PStringData(reinterpret_cast<CCharStringData*>(const_cast<char*>(name))) {
    assert(length==-1 && !live && !strcmp(name,"CCarryableDef"));
    ++live;
}
inline CCharString::~CCharString() { assert(live==1); --live; }
static const CDefClassBase::CSubDefInfo* __fastcall lookup(
        CThingBaseDef* def,void*,const CCharString& name) {
    assert(def==receiver.get() && !lookupCount && live);
    ++lookupCount;
    return found?&info:0;
}
static void __fastcall drop(CCarryableDef* def,void*) {
    assert(!count(def) && (def==fresh.get() || def==prior.get()));
    if(def==fresh.get()) ++droppedFresh;
    else ++droppedPrior;
}
inline CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) {
    assert(this==manager.get() && index==71 && !live && !fetchCount);
    ++fetchCount;
    if(!available) return CDefPointer<CDefClassBase>();
    CCarryableDef* p=reuse?prior.get():fresh.get();
    acquire(p);
    return CDefPointer<CDefClassBase>(p);
}
int main() {
    manager.get()->warm();
    { CCharString label("CCarryableDef"); }
    info.DefIndex=71;
    void* slots[15]={0};
    slots[14]=(void*)&lookup;
    void* release[2]={0};
    release[1]=(void*)&drop;
    void** table=slots;
    memcpy(receiver.bytes,&table,4);
    table=release;
    memcpy(prior.bytes,&table,4);
    memcpy(fresh.bytes,&table,4);
    CDefinitionManager* mgr=manager.get();
    memcpy(receiver.bytes+0x1c,&mgr,4);
    for(long i=0;i<8192;++i) {
        lookupCount=fetchCount=droppedFresh=droppedPrior=0;
        found=(i&1)!=0; available=(i&2)!=0; reuse=(i&4)!=0;
        CCarryableDef* initial=(i&8)?prior.get():0;
        if(initial) acquire(initial);
        const CCarryableDef* result=found?(available?(reuse?prior.get():fresh.get()):0):initial;
        {
            CDefPointer<const CCarryableDef> out(initial);
            bool ok=receiver.get()->GetSubDef(&out);
            assert(ok==found && lookupCount==1 && fetchCount==unsigned(found) && !live);
            assert(out.Get()==result && count(prior.get())==(result==prior.get()));
            assert(count(fresh.get())==(result==fresh.get()));
            assert(!droppedFresh && droppedPrior==(initial && result!=initial));
        }
        assert(!count(prior.get()) && !count(fresh.get()));
        assert(droppedFresh==(result==fresh.get()) && droppedPrior==(initial || result==prior.get()));
    }
    puts("005cc10e_TEST PASS 8192");
}

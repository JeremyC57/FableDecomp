#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#include "engine/CBaseObjectPointer.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#ifdef FABLE_TEST_REAL_POINTERS
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATESUBDEF
#define FABLE_RETAIL_DEFINITION_INDEX_OWNER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_CTOR_SETSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_ADDSYMBOLDIRTY
#endif
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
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
#ifdef FABLE_TEST_REAL_POINTERS
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#endif
#ifdef FABLE_TEST_REAL_POINTERS
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#endif
#ifdef FABLE_TEST_REAL_POINTERS
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#endif
#ifdef FABLE_TEST_REAL_POINTERS
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#else
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#endif
#define FABLE_RETAIL_VILLAGE_CRATE_TASKS_PASS33
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGMARKER
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CVILLAGETASKCARRYCRATE
#define FABLE_RETAIL_CTCCRATESTACK
#define FABLE_RETAIL_CDEFPOINTER
#define FABLE_RETAIL_CDEFPOINTER_ORIGINAL_DIRECT_DEREF_PASS26
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CCRATESTACKDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_WAREHOUSE_MOVE_CRATES_PASS29
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingMarker.h"
#include "engine/CCrateStackDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCCrateStack.h"
#include "engine/CTCVillage.h"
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
static Image<CThingMarker> things[4];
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
CBaseObject::CBaseObject():IntelligentPointer(0){++constructed;}
CBaseObject::~CBaseObject(){++destroyed;}
void CBaseObject::Validate() const{++validated;}

typedef CVillageTaskCarryCrate Task;
#ifndef FABLE_TEST_REAL_POINTERS
CVillageTaskBase::CVillageTaskBase(){}
CVillageTaskBase::~CVillageTaskBase(){}
Task::CVillageTaskCarryCrate(CThing& thing,bool pickup,long priority)
    : PCrateStack(&thing),Pickup(pickup),Priority(priority){}
Task::~CVillageTaskCarryCrate(){}
inline EVillageTaskType Task::GetTaskType() const{return VILLAGE_TASK_CARRY_CRATES;}
inline bool Task::IsValid() const{return true;}
inline bool Task::IsTaskAvailable() const{return true;}
inline bool Task::IsThingInvolvedWithTask(const CThing&) const{return false;}
inline void Task::RemoveThingFromTask(const CThing&,bool& out){out=false;}
inline bool Task::IsCreatureAssignedToTask(const CThing&) const{return false;}
inline void Task::AssignCreatureToTask(const CThing&){}
#endif

typedef CCountedPointer<Task> Ref;
namespace std {
template<> _List_base<CCountedPointer<CVillageTaskCarryCrate>,allocator<CCountedPointer<CVillageTaskCarryCrate> > >::~_List_base();
}
typedef std::list<Ref> Jobs;
#ifndef FABLE_TEST_REAL_POINTERS
template void CCountedPointer<CVillageTaskCarryCrate>::ReleaseData();
#endif

static void lifetime(unsigned seed){
    Jobs jobs;
    unsigned count=seed%5;
    {
        Ref nullRef(0);
        assert(!nullRef.Data && !nullRef.Info);
    }
    for(unsigned i=0;i<count;++i){
        unsigned j=(i+seed)%4;
        Ref r(new Task(*things[j].ptr(),(seed&1)!=0,-long(i)));
        assert(r.Data && r.Info && r.Info->Data==r.Data && r.Info->RefCount==1);
        jobs.push_back(r);
        assert(r.Info->RefCount==2);
    }
    unsigned n=0;
    for(Jobs::iterator it=jobs.begin();it!=jobs.end();++it,++n){
        assert((*it).Info->RefCount==1);
        assert((*it).Data->GetCrateStack()==things[(n+seed)%4].ptr());
        assert((*it).Data->IsPickup()==bool(seed&1));
    }
    assert(n==count);
    if(seed&4) {
        jobs.clear();
        assert(!(jobs.begin()!=jobs.end()));
        assert(constructed==destroyed);
    }
}
#ifdef FABLE_TEST_REAL_POINTERS

typedef CDefClassBase::CSubDefInfo Info;
static Image<CTCVillage> village;
static Image<CThingBaseDef> bases[4];
static Image<CCrateStackDef> defs[4];
static Image<CDefinitionManager> database;
static Info info[4];
static unsigned char stacks[4][32];
static unsigned count[4], components[4][2];
static unsigned markerNodes[5][4];
static unsigned lookups, names;
static void* methods[15];
CCharString::CCharString(const char* text,long n):PStringData(0){
    assert(!strcmp(text,"CCrateStackDef") && n==-1);
    ++names;
}
CCharString::~CCharString(){assert(!PStringData);}
static const Info* __fastcall lookup(const CDefClassBase* self,void*,const CCharString&){
    ++lookups;
    for(int i=0;i<4;++i)if(self==bases[i].ptr())return info+i;
    abort();
    return 0;
}
#ifdef FABLE_TEST_REAL_POINTERS
static unsigned slots[4][4];
static unsigned* byIndex[4];
void CDefinitionManager::LoadDef(unsigned long i)const{
    assert(this==database.ptr() && i<4);
    byIndex[i][3]=reinterpret_cast<unsigned>(defs[i].ptr());
}
#else
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long i){
    assert(this==database.ptr() && i>=0 && i<4);
    CDefPointer<CDefClassBase> p;
    p.Object=defs[i].ptr();
    p.Object->AddRef();
    return p;
}
long CTCCrateStack::GetNumCrates()const{
    for(int i=0;i<4;++i)if(reinterpret_cast<const void*>(this)==stacks[i])return count[i];
    abort();
    return 0;
}
template bool std::bitset<274>::test(unsigned)const;
#endif
static unsigned word(unsigned char* p,int offset){
    unsigned n;
    memcpy(&n,p+offset,4);
    return n;
}
static void scan(unsigned seed){
    Jobs jobs;
    CTCVillage* v=village.ptr();
    memcpy(village.data+0x60,&jobs,sizeof(jobs));
    put(village.data,0x70,markerNodes);
    methods[14]=reinterpret_cast<void*>(&lookup);
    unsigned n=seed%5, present=0;
    unsigned from=(seed*5+9)%16,to=(seed/11)%16;
    unsigned m=0;
    long input[5],output[5];
    unsigned nin=0,nout=0;
    for(unsigned i=0;i<4;++i){
        if(from&(1u<<i))input[nin++]=long(i)-2;
        if(to&(1u<<i))output[nout++]=long(i)-2;
        unsigned char* p=things[i].data;
        bool enabled=(seed&(1u<<(4+i)))!=0;
        p[0x36]=enabled?0x20:0;
        if(enabled && i<n)++present;
        count[i]=(seed/7+i)%3;
        memset(stacks[i],0,32);
        if(count[i]>0)put(stacks[i],16,nodes+i);
        if(count[i]>1)put(stacks[i],24,nodes+i);
        components[i][0]=181;
        components[i][1]=reinterpret_cast<unsigned>(stacks[i]);
        put(p,0x44,components[i]);put(p,0x48,components[i]+2);put(p,0x4c,components[i]+2);
        put(p,0x70,bases[i].ptr());
        put(bases[i].data,0,methods);
        put(bases[i].data,28,database.ptr());
        info[i].DefIndex=i;
        unsigned refs=7;
        memcpy(defs[i].data+4,&refs,4);
        defs[i].ptr()->StackType=long(i)-2;
        defs[i].ptr()->Priority=long(seed)-2025*long(i);
        markerNodes[i+1][3]=reinterpret_cast<unsigned>(nodes+i);
#ifdef FABLE_TEST_REAL_POINTERS
        byIndex[i]=slots[i];
        put(database.data,0xa4,byIndex);
#endif
    }
    if(nin && (seed&2)){input[nin]=input[0];++nin;}
    if(nout && (seed&4)){output[nout]=output[0];++nout;}
    for(unsigned i=0;i<=n;++i){
        markerNodes[i][0]=reinterpret_cast<unsigned>(markerNodes+(i==n?0:i+1));
        markerNodes[i][1]=reinterpret_cast<unsigned>(markerNodes+(i?i-1:n));
    }
    std::vector<long> source(nin),dest(nout);
    for(unsigned i=0;i<nin;++i)source[i]=input[i];
    for(unsigned i=0;i<nout;++i)dest[i]=output[i];
    jobs.push_back(Ref(new Task(*things[0].ptr(),true,-1)));
    lookups=names=0;
    v->AddCrateTasksFromAndTo(source,dest);
    assert(names==2*present && lookups==names);
    Jobs::iterator it=jobs.begin();
    for(int pickup=0;pickup<2;++pickup){
        for(unsigned i=0;i<n;++i){
            if(!things[i].data[0x36] || !((pickup?from:to)&(1u<<i)))continue;
            unsigned total=pickup?count[i]:2-count[i];
            for(unsigned j=0;j<total;++j){
                assert(it!=jobs.end());
                Ref& r=*it;
                assert(r.Info->RefCount==1 && r.Data==r.Info->Data);
                assert(r->GetCrateStack()==things[i].ptr() && r->IsPickup()==(pickup!=0));
                assert(word(reinterpret_cast<unsigned char*>(r.Data),28)==unsigned(defs[i].ptr()->Priority));
                assert(r->GetTaskType()==VILLAGE_TASK_CARRY_CRATES);
                ++it;
                ++m;
            }
        }
    }
    assert(!(it!=jobs.end()) && constructed==destroyed+int(m));
    for(int j=0;j<4;++j)assert(word(defs[j].data,4)==7);
    jobs.clear();
    assert(constructed==destroyed);
}
#endif

int main(){
    for(unsigned seed=0;seed<4096;++seed){
        prepare();
        lifetime(seed);
        assert(constructed==destroyed);
#ifdef FABLE_TEST_REAL_POINTERS
        scan(seed);
#endif
        for(int i=0;i<4;++i)assert(nodes[i].refcount==3);
    }
    puts("0066066d_TEST PASS 4096 crate lifetimes");
    return 0;
}

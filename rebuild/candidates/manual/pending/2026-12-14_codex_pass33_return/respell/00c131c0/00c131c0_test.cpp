#define FABLE_RETAIL_EVENT_LIST_PLAY_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#include "libpk/CPKVoiceParams.h"
#include "libpk/CCustomDriver.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCProtectionInstance.h"
#include <string.h>
extern PKCCriticalSection g_lock_0143bb14;
FABLE_STATIC_ASSERT(offsetof(CSoundEventManager,m_events)==0x2c);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,ActiveGroups)==0xd8);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,Groups)==0x318);
FABLE_STATIC_ASSERT(offsetof(CSoundEventManager,m_nextId)==0x88c);

#include <stdio.h>
#include <stdlib.h>
#include <new>
static void check(bool ok) { if (!ok) abort(); }
template<class T> static void retain(T p) { check(p!=0); }
template<class T> union Image {
    double align;
    unsigned char bytes[sizeof(T)];
    T* clear() { memset(bytes,0,sizeof bytes); return reinterpret_cast<T*>(bytes); }
};
static CSoundEventManager* manager;
static CSoundEventGroup* group;
static CSoundEvent* event;
static unsigned calls;

inline PKCCriticalSection::PKCCriticalSection() {}
inline PKCCriticalSection::~PKCCriticalSection() {}
PKCCriticalSection g_lock_0143bb14;
static unsigned depth,entered,left;
inline PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* lock)
    : m_pSection(lock),m_tick(++depth) {
    check(lock==&g_lock_0143bb14);
    ++entered;
}
inline PKCProtectionInstance::~PKCProtectionInstance() {
    check(m_tick==depth && m_pSection==&g_lock_0143bb14);
    --depth;
    ++left;
}

struct Drivers : CSoundDriverList {
    void Slot0(){abort();} void Slot1(){abort();} void Slot2(){abort();} void Slot3(){abort();} void Slot6(){abort();}
    unsigned long count,valid;
    CDriver* objects[8];
    long IsValid(unsigned long index){ check(index<count); return (valid>>index)&1; }
    unsigned long GetCount(){return count;}
    CDriver* GetItem(unsigned long index){check(IsValid(index)!=0); return objects[index];}
};
struct Source : CObject_00c196a0 {
    void Slot0(){abort();} void Slot1(){abort();} void Slot2(){abort();} void Slot3(){abort();} void Slot4(){abort();}
    Drivers list;
    CSoundDriverList* GetList(){return &list;}
};

static Image<CSoundEvent> nodes[8];
static Image<CDriver> objects[8];
static Source source;
static CPKVoiceParams* params;
static unsigned active,linked,allocated;
inline CSoundEvent* CSoundEventManager::StartEvent(CDriver* d,long arg,const CPKVoiceParams* p,long* out) {
    check(this==manager && depth==1 && !arg && !out && p==params);
    unsigned i=0;
    while (i<8 && source.list.objects[i]!=d) ++i;
    check(i<source.list.count && source.list.IsValid(i));
    ++calls;
    if (!(active & (1U<<i))) return 0;
    CSoundEvent* node=nodes[i].clear();
    node->Index=20+i;
    return node;
}
inline CSoundEventGroup* CSoundEventSet::AllocateGroup() {
    check(this==&manager->m_events && !allocated);
    ++allocated;
    return group;
}
inline void CSoundEventGroup::AddMember(CSoundEvent* node) {
    check(this==group && !node->Group); node->Group=this; ++linked;
}
inline void CSoundEventGroup::Initialise(CSoundEventManager* m,long id,CSoundEvent* node) {
    check(m==manager && this==group && m->m_nextId==id+1 && !linked); Index=id; AddMember(node);
}
int main() {
    { PKCProtectionInstance testLock(&g_lock_0143bb14); check(depth==1); }
    check(!depth && entered==left);
    Image<CSoundEventManager> a; Image<CSoundEventGroup> g; Image<CPKVoiceParams> image;
    manager=a.clear(); params=image.clear();
    retain(&CSoundEventManager::StartEvent);
    retain(&CSoundEventSet::AllocateGroup);
    retain(&CSoundEventGroup::Initialise); retain(&CSoundEventGroup::AddMember);
    for(unsigned j=0;j<8;++j) source.list.objects[j]=objects[j].clear();
    for(unsigned i=0;i<8192;++i) {
        group=g.clear(); manager->m_nextId=100+i;
        source.list.valid=i&255; source.list.count=i%9; active=i>>5;
        calls=linked=allocated=0;
        unsigned attempted=0,started=0; long result=-1;
        for(unsigned k=0;k<source.list.count;++k) if ((i>>k)&1) {
            ++attempted;
            if ((active>>k)&1) {++started; result=20+k;}
        }
        if(started>=2) result=100+i;
        check(manager->PlaySoundList(&source,params)==result);
        check(!depth && entered==left && calls==attempted);
        check(allocated==(started>=2) && linked==(started>=2 ? started : 0));
        check(manager->m_nextId==long(100+i+allocated));
    }
    puts("00c131c0_TEST PASS 8192 cases"); return 0;
}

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

static CObject_00c196a0* found;
static const LHA::CET* key;
inline CObject_00c196a0* CObjectMap_00c196a0::Find(const SObjectKey_00c196a0* entry) {
    check(depth==1 && this==manager->Owner->EventMap && entry==reinterpret_cast<const SObjectKey_00c196a0*>(key));
    ++calls;
    return found;
}

static LHA::CEventPlayOptions* settings;
inline long CSoundEventManager::PlaySoundList(CObject_00c196a0* owner,const LHA::CEventPlayOptions& options) {
    check(depth==1 && this==manager && owner==found && &options==settings && calls==1);
    ++calls;
    return long(options.UserData)-4;
}
int main() {
    { PKCProtectionInstance testLock(&g_lock_0143bb14); check(depth==1); }
    check(!depth && entered==left);
    Image<CSoundEventManager> a; Image<LHA::CEventPlayOptions> c; Image<CSoundSystem> system;
    Source source; CObjectMap_00c196a0 lookup; unsigned long token[5]={0};
    manager=a.clear(); settings=c.clear(); manager->Owner=system.clear(); manager->Owner->EventMap=&lookup;
    key=reinterpret_cast<const LHA::CET*>(token);
    retain(&CObjectMap_00c196a0::Find);
    long (CSoundEventManager::*method)(CObject_00c196a0*,const LHA::CEventPlayOptions&)=&CSoundEventManager::PlaySoundList;
    retain(method);
    for(int i=0;i<8192;++i) {
        calls=0; found=i&1 ? &source : 0; settings->UserData=i;
        check(manager->CSoundEventManager::PlayEvent(*key,*settings)==(found ? i-4 : -1));
        check(!depth && entered==left && calls==(found ? 2U : 1U));
    }
    puts("00c133d0_TEST PASS 8192 cases"); return 0;
}

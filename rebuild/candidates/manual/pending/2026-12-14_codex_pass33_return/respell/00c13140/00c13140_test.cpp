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
FABLE_STATIC_ASSERT(offsetof(CSoundEvent,Index)==12);

#include <assert.h>
#include <stdio.h>
#include <string.h>
template<class T> union Storage {
    double align;
    unsigned char image[sizeof(T)];
    T* clear() { memset(image,0,sizeof image); return reinterpret_cast<T*>(image); }
};
template<class T> static void retain(T f){ assert(f!=0); }

static void check(bool ok) { assert(ok); }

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

static CSoundEventManager* expectedManager;
static CDriver* expectedDriver;
static long expectedFlags;
static const CPKVoiceParams* expectedParams;
static CSoundEvent* result;
static unsigned calls;
inline CSoundEvent* CSoundEventManager::StartEvent(CDriver* driver,long flags,const CPKVoiceParams* params,long* id) {
    check(depth==1 && this==expectedManager && driver==expectedDriver && flags==expectedFlags);
    check(params==expectedParams && id==0);
    ++calls;
    return result;
}
int main() {
    retain(&CSoundEventManager::StartEvent);
    { PKCProtectionInstance smoke(&g_lock_0143bb14); }
    Storage<CSoundEventManager> manager;
    Storage<CDriver> drivers[2];
    Storage<CPKVoiceParams> params;
    Storage<CSoundEvent> event;
    expectedManager=manager.clear();
    for(long i=0;i<65536;++i) {
        expectedDriver=drivers[i&1].clear();
        expectedParams=i&2 ? params.clear() : 0;
        expectedFlags=i&4 ? -i : i;
        result=i&8 ? event.clear() : 0;
        long index=i&16 ? i+3 : -i-2;
        if(result) result->Index=index;
        long value=expectedManager->Play(reinterpret_cast<long>(expectedDriver),expectedFlags,expectedParams);
        check(value==(result ? index : -1));
        check(!depth && entered==left && calls==unsigned(i+1));
    }
    puts("00c13140_TEST PASS 65536 cases");
    return 0;
}

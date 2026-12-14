#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_C3DVECTOR
#include "libpk/CCustomDriver.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/PKCProtectionInstance.h"
inline PKCCriticalSection::PKCCriticalSection() {}
inline PKCCriticalSection::~PKCCriticalSection() {}
PKCCriticalSection g_lock_0143bb14;
static void check(bool ok) { if (!ok) abort(); }
static unsigned int depth,entered,left;
inline PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* lock) : m_pSection(lock), m_tick(++depth) {
    check(lock==&g_lock_0143bb14);
    ++entered;
}
inline PKCProtectionInstance::~PKCProtectionInstance() {
    check(m_tick==depth && m_pSection==&g_lock_0143bb14);
    --depth;
    ++left;
}
template<class T> static void retain(T f) { check(f!=0); }
template<class T> union Storage {
    unsigned long align;
    unsigned char bytes[sizeof(T)];
    T* clear() { memset(bytes,0,sizeof(bytes)); return reinterpret_cast<T*>(bytes); }
};
static CSoundEventManager* manager;
static CDriver* driver;
static CPKVoiceParams* voice;
static CSample* sample;
static CSoundEvent* result;
static long supplied, flags;

static long* expectedID;
static int calls;
inline CSoundEvent* CSoundEventManager::StartEvent(CSample* s, const CSoundPlayParameters* p, long value,
                                                   CDriver* d, const CPKVoiceParams* v, long* id) {
    check(depth==1 && this==manager && d==driver);
    check(s==sample && p==&driver->Params && v==voice && value==flags && id==expectedID);
    ++calls;
    return result;
}
int main() {
    typedef CSoundEvent* (CSoundEventManager::*Start)(CSample*, const CSoundPlayParameters*, long, CDriver*, const CPKVoiceParams*, long*);
    retain(static_cast<Start>(&CSoundEventManager::StartEvent));
    { PKCProtectionInstance probe(&g_lock_0143bb14); }
    Storage<CSoundEventManager> host;
    Storage<CDriver> driverData;
    Storage<CPKVoiceParams> params;
    Storage<CSample> sound;
    Storage<CSoundEvent> event;
    manager=host.clear();
    driver=driverData.clear();
    voice=params.clear();
    for (int i=0;i<8192;++i) {
        flags=(i&1)?-i:i;
        supplied=i*101;
        expectedID=(i&2)?&supplied:0;
        sample=(i&4)?sound.clear():0;
        result=(i&8)?event.clear():0;
        driver->m_pSample=sample;
        check(manager->StartEvent(driver,flags,voice,expectedID)==result);
        check(calls==i+1 && depth==0 && entered==left && entered==unsigned(i+2));
        check(supplied==i*101);
    }
    puts("00c12cd0_TEST PASS (8192 locked driver calls)");
    return 0;
}

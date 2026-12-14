#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Descriptive: CScriptHost and the custom driver use the same sample key and typed driver list.
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_SCRIPT_HOST_PLAY_STRUCT_PASS33
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include "libpk/CScriptHost.h"
FABLE_STATIC_ASSERT_AT(311, sizeof(CSample)==32);
FABLE_STATIC_ASSERT_AT(312, offsetof(CScriptHost,Drivers)==0x50);
FABLE_STATIC_ASSERT_AT(313, offsetof(CScriptHost,Samples)==0x2c);

#define CHECK(e) do { if (!(e)) { printf("check failed at line %d\n",__LINE__); exit(1); } } while (0)
static CScriptHost* host;
static CSample* samples[8];
static CDriver* drivers[24];
static unsigned count,unlinked,released,freed,asked,lookups;
static CSample* last;
static void* pending;
void __cdecl operator delete(void* p)
{
    if (pending) {
        CHECK(p == pending);
        pending = 0;
        ++freed;
    }
    free(p);
}
inline CScriptHost::CScriptHost(void* source) : Owner(source),Samples(samples),SampleCount(0),Deferred(0) {}
inline CScriptHost::~CScriptHost() {}
inline void CScriptHost::Post() { abort(); }
inline long CScriptHost::GetEventCount() { abort(); return 0; }
inline void* CScriptHost::GetEventByIndex(unsigned long) { abort(); return 0; }
inline void CScriptHost::ClearEvents() { abort(); }
inline long CScriptHost::GetQueuedEvent(long,long*,long*) { abort(); return 0; }
inline bool CScriptHost::TryActivate(void*) { abort(); return false; }
inline CSample::~CSample()
{
    CHECK(m_pHost==host && !pending);
    unsigned n=0;
    for (; n<count; ++n) CHECK(drivers[n]->m_pSample!=this);
    for (n=0; n<host->SampleCount && samples[n]!=this; ++n) {}
    CHECK(n<host->SampleCount);
    last=this;
    --host->SampleCount;
    for (; n<host->SampleCount; ++n) samples[n]=samples[n+1];
    ++released;
}
inline CSoundPlayParameters::CSoundPlayParameters() {}
int CDriver::CalculateNumBytesToHold16BitData() { abort(); return 0; }
int CDriver::SyncLoad16BitData(void*,unsigned int&,unsigned int&) { abort(); return 0; }
int CDriver::GetNumChannels() { abort(); return 0; }
int CDriver::GetSampleRate() { abort(); return 0; }
float CDriver::GetApproxDurationInSecs() { abort(); return 0; }
inline CDriverList::CDriverList() : PKCTRList<CDriver>(0) {}
inline CDriverList::~CDriverList() {}
inline int CDriverList::IsEqual(const void*,const void*) const { abort(); return 0; }
inline int CDriverList::IsLess(const void*,const void*) const { abort(); return 0; }
inline int CDriverList::IsKeyEqual(const void*,const void*) const { abort(); return 0; }
inline int CDriverList::IsKeyLess(const void*,const void*) const { abort(); return 0; }
inline void CDriverList::TransferAllFrom(PKCTRList<CDriver>*) { abort(); }
template<class T> inline void PKCTRList<T>::MorphToArray() { abort(); }
template<class T> inline void PKCTRList<T>::MorphToTree() { abort(); }
template<class T> inline T* PKCTRList<T>::Find(const T*) { abort(); return 0; }
template<> inline void PKCTRList<CDriver>::Add(CDriver* d)
{
    CHECK(this==&host->Drivers && count<24 && d && d->m_pSample->m_pHost==host);
    drivers[count++]=d;
}
template<class T> inline void PKCTRList<T>::ForEach(void*) { abort(); }
template<class T> inline T* PKCTRList<T>::GetLast() { abort(); return 0; }
template<class T> inline T* PKCTRList<T>::GetItemByIndex(long) { abort(); return 0; }
template<class T> inline void PKCTRList<T>::Reserve(long) { abort(); }
template<class T> inline long PKCTRList<T>::GetCount() { abort(); return 0; }
template<> inline void PKCTRList<CDriver>::Remove(CDriver* d)
{
    CHECK(this==&host->Drivers && !pending);
    unsigned i=0;
    for (; i<count && drivers[i]!=d; ++i) {}
    CHECK(i<count);
    --count;
    for (; i<count; ++i) drivers[i]=drivers[i+1];
    pending=d;
    ++unlinked;
}
template<> inline CDriver* PKCTRList<CDriver>::GetFirst()
{
    CHECK(this==&host->Drivers && !pending);
    ++asked;
    return count ? drivers[0] : 0;
}
inline CDriver* CDriverList::FindByKey(CSample* const& key)
{
    CHECK(this==&host->Drivers && !pending);
    ++lookups;
    for (unsigned i=0; i<count; ++i)
        if (drivers[i]->m_pSample==key) return drivers[i];
    return 0;
}
#ifndef FABLE_TEST_HOST_CHAIN
inline CDriver::~CDriver() { host->Drivers.Remove(this); }
inline CDriver::CDriver(CSample* sample,const CSoundPlayParameters& p) : m_pSample(sample),Params(p)
{
    host->Drivers.Add(this);
}
inline void CScriptHost::DestroyOwner(CSample* s)
{
    CHECK(this==host && s);
    for (unsigned i=count; i; --i)
        if (drivers[i-1]->m_pSample==s) delete drivers[i-1];
    delete s;
}
inline bool CSample::IsUnreferenced() const { return m_references==0; }
void (CScriptHost::*destroyFixture)(CSample*) = &CScriptHost::DestroyOwner;
bool (CSample::*isFreeFixture)() const = &CSample::IsUnreferenced;
#endif
int main()
{
    CScriptHost h(0);
    host=&h;
    for (unsigned iter=0; iter<4096; ++iter) {
        CHECK(!count && !h.SampleCount && !pending);
        unsigned n=iter%9, pick=iter/9, eligible=0, purgeDrivers=0;
        last=0;
        unlinked=released=freed=asked=lookups=0;
        h.Deferred=(iter&1) ? 1 : 0;
        for (unsigned i=0; i<n; ++i) {
            CSample* s=new CSample;
            samples[h.SampleCount++]=s;
            s->m_pHost=&h;
            s->m_references=(pick&(1u<<i)) ? (unsigned short)(0xffff-i) : 0;
            unsigned copies=(pick+i)%4;
            if (!s->m_references) {
                ++eligible;
                purgeDrivers+=copies;
            }
            for (unsigned j=0; j<copies; ++j) {
                CSoundPlayParameters params;
                memset(&params,(iter+31*j+i)&255,sizeof(params));
                unsigned at=count;
#ifdef FABLE_TEST_HOST_CHAIN
                CDriver* d=(iter&1) ? h.CreateDriver(s,params) : new CDriver(s,params);
#else
                CDriver* d=new CDriver(s,params);
#endif
                CHECK(count==at+1 && drivers[at]==d && d->m_pSample==s);
                CHECK(!memcmp(&d->Params,&params,sizeof(params)));
            }
        }
        const unsigned before=count;
        h.PurgeUnreferencedOwners();
        CHECK(released==(h.Deferred ? eligible : 0));
        CHECK(freed==(h.Deferred ? purgeDrivers : 0));
        if (h.Deferred)
            for (unsigned k=0;k<h.SampleCount;++k) CHECK(samples[k]->m_references!=0);
        CHECK(!pending && freed==unlinked);
        while (count) delete drivers[count-1];
        while (h.SampleCount) delete samples[0];
        CHECK(freed==before && released==n);
    }
    puts("4096 sample and driver lifetime cases");
    puts("00c0ec90_TEST PASS");
    return 0;
}

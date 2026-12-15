#define FABLE_TEST_LINK_SUBJECT
#ifdef FABLE_TEST_WITH_DRIVER_OWNERS
#define FABLE_RETAIL_SCRIPT_HOST_PLAY_STRUCT_PASS33
#include <stdio.h>
#include <stdlib.h>
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#include "libpk/CScriptHost.h"
#include "libpk/CSoundPlayParameters.h"
#include "libpk/PKCCustomDrivers.h"
#include "libpk/CAudioFormat.h"
#include "libpk/CCustomDriver.h"
#include "libpk/PKCProtectionInstance.h"

#define CHECK(c) do { if (!(c)) { printf("fixture line %d\n", __LINE__); exit(1); } } while (0)

static int lockDepth, entries, stage, releases, data, postop, sampleNull;
static const LHA::C16BitDescriptor* desc;
static const LHA::CResourceOptions* opts;
static CScriptHost* expected;
static CSoundPlayParameters* packed;
struct TestDriver : CDriver {
    virtual int CalculateNumBytesToHold16BitData() { return 0; }
    virtual int SyncLoad16BitData(void*, unsigned int&, unsigned int&) { return 0; }
    virtual int GetNumChannels() { return 1; }
    virtual int GetSampleRate() { return 44100; }
    virtual float GetApproxDurationInSecs() { return 1.0f; }
};
static CSample sample;
static TestDriver driver;
inline CSample::~CSample() {}
PKCCriticalSection g_lock_0143bb14;
inline PKCCriticalSection::PKCCriticalSection() {}
inline PKCCriticalSection::~PKCCriticalSection() {}
inline PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* p) : m_pSection(p), m_tick(0) {
    CHECK(p==&g_lock_0143bb14 && lockDepth++==0);
    ++entries;
}
inline PKCProtectionInstance::~PKCProtectionInstance() { CHECK(--lockDepth==0); }
inline CScriptHost::CScriptHost(void* owner) : Owner(owner) {}
inline CScriptHost::~CScriptHost() {}
inline void CScriptHost::Post() { CHECK(!lockDepth); ++postop; delete this; }
inline long CScriptHost::GetEventCount() { return 0; }
inline void* CScriptHost::GetEventByIndex(unsigned long) { return 0; }
inline void CScriptHost::ClearEvents() {}
inline long CScriptHost::GetQueuedEvent(long,long*,long*) { return 0; }
inline bool CScriptHost::TryActivate(void*) { return false; }
inline unsigned long CAudioFormat::SamplesToBytes(unsigned long n) {
    CHECK(lockDepth==1 && stage<2);
    CHECK(m_channels==static_cast<unsigned short>(desc->NumChannels) && m_codec==0);
    CHECK(m_length==desc->ByteSize && m_sampleRate==desc->SampleRate);
    CHECK(n==(stage==0 ? desc->LoopStart : desc->LoopStart+desc->LoopLength));
    ++stage;
    return n*2*m_channels;
}
inline CSample* CScriptHost::CreateMemorySample(const CAudioFormat& f, void* p, unsigned int riff) {
    CHECK(this==expected && lockDepth==1 && stage++==2);
    CHECK(p==&data && riff==desc->ContainsRiffEncoding);
    unsigned long first=desc->LoopStart*2*static_cast<unsigned short>(desc->NumChannels);
    unsigned long last=(desc->LoopStart+desc->LoopLength)*2*static_cast<unsigned short>(desc->NumChannels);
    bool keep=first<=last && first<desc->ByteSize && last<desc->ByteSize;
    CHECK(f.m_loopStart==(keep?first:0) && f.m_loopEnd==(keep?last:0));
    sample.m_pHost=this;
    return sampleNull ? 0 : &sample;
}
inline CSoundPlayParameters::CSoundPlayParameters() {
    if (lockDepth) { CHECK(stage++==3); packed=this; }
}
#define CHECK_SETTER(name,type,member,n) inline void CSoundPlayParameters::name(type value) { CHECK(this==packed && lockDepth==1 && stage++==n && value==opts->member); }
CHECK_SETTER(SetGain,float,Gain,4)
CHECK_SETTER(SetPitch,float,Pitch,5)
CHECK_SETTER(SetPitchVar,float,PitchVar,6)
CHECK_SETTER(SetMinDist,float,MinDist,7)
CHECK_SETTER(SetMaxDist,float,MaxDist,8)
CHECK_SETTER(SetPriority,unsigned int,Priority,9)
CHECK_SETTER(SetLoopCount,int,LoopCount,10)
CHECK_SETTER(SetGainSendFaders,unsigned short,GainSendFaders,11)
CHECK_SETTER(SetPitchSendFaders,unsigned short,PitchSendFaders,12)
CHECK_SETTER(SetGroup,unsigned int,Group,13)
CHECK_SETTER(SetInterruptable,bool,Interruptable,14)
CHECK_SETTER(SetProbability,float,Probability,15)
inline CDriver* CScriptHost::CreateDriver(CSample* s, const CSoundPlayParameters& p) {
    CHECK(this==expected && stage++==16 && lockDepth==1 && packed==&p);
    CHECK(s==(sampleNull ? 0 : &sample));
    driver.m_pSample=s;
    return s ? &driver : 0;
}
inline void CScriptHost::DeleteDriver(CDriver* d) { CHECK(lockDepth==1 && this==expected && d==&driver && releases++==0); }
inline void CScriptHost::DestroyOwner(CSample* s) { CHECK(lockDepth==1 && this==expected && s==&sample && releases++==1); }
template<class T> static void require(T method) { CHECK(method!=0); }
static void checkDependencies() {
    require(&CAudioFormat::SamplesToBytes);
    require(&CScriptHost::CreateMemorySample);
    require(&CScriptHost::CreateDriver);
    require(&CScriptHost::DeleteDriver);
    require(&CScriptHost::DestroyOwner);
    require(&CSoundPlayParameters::SetGain);
    require(&CSoundPlayParameters::SetPitch);
    require(&CSoundPlayParameters::SetPitchVar);
    require(&CSoundPlayParameters::SetMinDist);
    require(&CSoundPlayParameters::SetMaxDist);
    require(&CSoundPlayParameters::SetPriority);
    require(&CSoundPlayParameters::SetLoopCount);
    require(&CSoundPlayParameters::SetGainSendFaders);
    require(&CSoundPlayParameters::SetPitchSendFaders);
    require(&CSoundPlayParameters::SetGroup);
    require(&CSoundPlayParameters::SetInterruptable);
    require(&CSoundPlayParameters::SetProbability);
    CScriptHost host(&data);
    CHECK(host.Owner==&data);
    PKCProtectionInstance guard(&g_lock_0143bb14);
    CHECK(lockDepth==1);
}
int main() {
    checkDependencies();
    int cases=0;
    {
        PKCCustomDrivers owner(&data), other(&driver);
        LHA::CCustomDrivers* api=&owner;
        CHECK(owner.m_pSource==&data && owner.m_pHelper->Owner==&data);
        expected=owner.m_pHelper;
        const unsigned int lengths[]={0,1,3,4,8,18,0xffffffff};
        const unsigned int offsets[]={0,1,4,0x7fffffff,0xffffffff};
        const unsigned int channels[]={1,2,0x10001};
        for (int ci=0;ci<3;++ci) for(int li=0;li<7;++li)
        for (int x=0;x<5;++x) for(int y=0;y<5;++y) for(sampleNull=0;sampleNull<2;++sampleNull) {
            LHA::C16BitDescriptor d={channels[ci],lengths[li],ci&1,22050+ci,offsets[x],offsets[y]};
            LHA::CResourceOptions o; desc=&d; opts=&o;
            o.Gain=0.125f; o.Pitch=0.25f; o.PitchVar=0.375f;
            o.MinDist=-1.0f; o.MaxDist=12.0f; o.Priority=0xffffffff; o.LoopCount=-11;
            o.GainSendFaders=0x102; o.PitchSendFaders=0xff00; o.Group=d.ByteSize;
            o.Interruptable=(ci!=0); o.Probability=0.75f;
            stage=0; releases=0; entries=0;
            CHECK(api->Add16BitDriver(&data,d,o)==(sampleNull ? 0 : &driver));
            CHECK(stage==17 && entries==1 && !lockDepth);
            CHECK(api->RemoveDriver(0)==-1 && !releases);
            driver.m_pSample=&sample; sample.m_pHost=other.m_pHelper;
            CHECK(api->RemoveDriver(&driver)==-1 && !releases);
            sample.m_pHost=owner.m_pHelper;
            CHECK(api->RemoveDriver(&driver)==0 && releases==2 && !lockDepth && entries==4);
            ++cases;
        }
    }
    CHECK(postop==2 && cases==1050);
    printf("%d cases\n%s_TEST PASS\n",cases,"00c16580");
    return 0;
}

#else
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#include "libpk/CScriptHost.h"
#include "libpk/PKCCustomDrivers.h"

static unsigned posts;
static CScriptHost* expectedHost;
static PKCCustomDrivers* active;
static void* source;

CScriptHost::CScriptHost(void* owner) : Owner(owner) {}
CScriptHost::~CScriptHost() {}
inline void CScriptHost::Post()
{
    if (this != expectedHost || active->m_pHelper != this || active->m_pSource != source)
        abort();
    ++posts;
}
long CScriptHost::GetEventCount() { abort(); return 0; }
void* CScriptHost::GetEventByIndex(unsigned long) { abort(); return 0; }
void CScriptHost::ClearEvents() { abort(); }
inline long CScriptHost::GetQueuedEvent(long, long*, long*) { abort(); return 0; }
bool CScriptHost::TryActivate(void*) { abort(); return false; }

inline LHA::CDriver* PKCCustomDrivers::Add16BitDriver(void*, const LHA::C16BitDescriptor&,
                                             const LHA::CResourceOptions&)
{
    abort();
    return 0;
}
inline int PKCCustomDrivers::RemoveDriver(LHA::CDriver*) { abort(); return 0; }

inline PKCCustomDrivers::PKCCustomDrivers(void* source) : m_pSource(source), m_pHelper(0) {}
template<class T> static void require(T method) { if (!method) abort(); }
int main()
{
    require(&PKCCustomDrivers::Add16BitDriver);
    require(&PKCCustomDrivers::RemoveDriver);
    CScriptHost first(0), second(&first);
    CScriptHost* hosts[] = {0, &first, &second};
    unsigned cases = 0;
    for (unsigned i = 0; i < 3; ++i) {
        for (unsigned j = 0; j < 3; ++j) {
            // Exercise just the release method, without pulling in the landed constructor.
            union { void* align; unsigned char data[sizeof(PKCCustomDrivers)]; } image;
            memset(image.data, 0, sizeof(image.data));
            active = new(image.data) PKCCustomDrivers(hosts[i]);
            source = hosts[i];
            expectedHost = hosts[j];
            if (active->m_pSource != source || active->m_pHelper) abort();
            active->m_pHelper = expectedHost;
            posts = 0;
            active->~PKCCustomDrivers();
            void* finalFields[3];
            memcpy(finalFields, image.data, sizeof(finalFields));
            if (!finalFields[0] || finalFields[1] != source || finalFields[2] != 0)
                return 1;
            if (posts != (expectedHost ? 1u : 0u))
                return 2;
            ++cases;
        }
    }
    printf("%u release cases\n", cases);
    puts("00c16580_TEST PASS");
    return 0;
}

#endif

#define FABLE_RETAIL_MEMORY_SAMPLE_PASS33
#define FABLE_RETAIL_STREAM_SAMPLE_READ_PASS33
#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_SCRIPT_HOST_PLAY_STRUCT_PASS33
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include "libpk/CScriptHost.h"
FABLE_STATIC_ASSERT(sizeof(CSample)==0x20);
FABLE_STATIC_ASSERT(sizeof(CMemorySample)==0x28);
FABLE_STATIC_ASSERT(offsetof(CScriptHost,Samples)==0x2c);
FABLE_STATIC_ASSERT(offsetof(CMemorySample,Data)==0x20);

#include "libpk/CVtable012b2ab0.h"
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CStreamBlockReader.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void __cdecl operator delete[](void*);
#define CHECK(e) do { if (!(e)) { printf("check failed at line %d\n",__LINE__); exit(1); } } while (0)
static CScriptHost* host;
static CSample* samples[8];
static CDriver* drivers[24];
static unsigned count,unlinked,released,freed,asked,lookups;
static CSample* last;
static void* pending;

static unsigned posts,locks,held,parses;
CScriptHost::CScriptHost(void* source) : Payload(0),Owner(source),Deferred(0) {
    Samples.m_data=0;
    Samples.m_capacity=Samples.m_count=0;
}
CScriptHost::~CScriptHost() {
    CHECK(!Samples.m_count);
    delete[] Samples.m_data;
}
void CScriptHost::Post() { CHECK(!held); ++posts; delete this; }
inline long CScriptHost::GetEventCount() { abort(); return 0; }
inline void* CScriptHost::GetEventByIndex(unsigned long) { abort(); return 0; }
inline void CScriptHost::ClearEvents() { abort(); }
inline long CScriptHost::GetQueuedEvent(long,long*,long*) { abort(); return 0; }
inline bool CScriptHost::TryActivate(void*) { abort(); return false; }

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


PKCCriticalSection::PKCCriticalSection() {}
PKCCriticalSection::~PKCCriticalSection() {}
PKCCriticalSection g_lock_0143bb14;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* p) : m_pSection(p),m_tick(0) {
    CHECK(p==&g_lock_0143bb14 && !held);
    ++held;
    ++locks;
}
PKCProtectionInstance::~PKCProtectionInstance() { CHECK(held==1); --held; }
unsigned long __fastcall GetStreamBlockOffset(CStreamBlockReader*,unsigned long) { abort();return 0; }
long __fastcall GetStreamBlockTail(CStreamBlockReader*,long,long) { abort();return 0; }
unsigned long CAudioFormat::SamplesToBytes(unsigned long n) { return n*m_channels*2; }
unsigned long CAudioFormat::BytesToSamples(unsigned long n) { return n/(2*m_channels); }
float CAudioFormat::BytesToSeconds(unsigned long n) { return float(n)/float(2*m_sampleRate*m_channels); }
long __fastcall ReadChunkExtent_00c347b0(void*,void* size,long* begin,long* n) {
    CHECK(held==1 && (unsigned long)size>5);
    ++parses;
    *begin=5;
    *n=(long)size-5;
    return 1;
}
long __fastcall DecodeAdpcmToPcm(CAudioFormat*,const void*,void*,unsigned long) { abort();return -1; }
float g_defaultRangeMin=1.0f,g_defaultRangeMax=20.0f;
int main() {
    unsigned char data[256],output[256];
    unsigned expectedParses=0;
    {
        CVtable012b2ab0 owner(data),other(output);
        LHA::CCustomDrivers* api=&owner;
        LHA::CCustomDrivers* second=&other;
        host=owner.m_pHelper;
        for (unsigned i=0;i<4096;++i) {
            LHA::C16BitDescriptor desc={1+i%2,16+i%229,(i>>1)&1,22050+i,i%5,i%9};
            LHA::CResourceOptions options;
            unsigned bytes=desc.ByteSize;
            memset(data,i,bytes);
            memset(output,0,sizeof(output));
            options.Gain=(i&7)*0.125f;
            options.Pitch=0.5f+(i&15)*0.25f;
            options.PitchVar=((i>>4)&7)*0.125f;
            options.MinDist=i&64 ? 2.0f : 1.0f;
            options.MaxDist=i&128 ? 30.0f : 20.0f;
            options.Priority=0x10000u+i;
            options.LoopCount=int(i)-2048;
            options.GainSendFaders=(unsigned short)(i*31);
            options.PitchSendFaders=(unsigned short)(i*19);
            options.Group=i+7;
            options.Interruptable=(i & 256)!=0;
            options.Probability=(i&3)*0.25f;
            LHA::CDriver* driver=api->Add16BitDriver(i&8 ? data : 0,desc,options);
            CHECK(driver && !held && count==1);
            const unsigned char* codes=reinterpret_cast<const unsigned char*>(&drivers[0]->Params);
            CHECK(codes[0]==(i&7)*127/8 && codes[1]==((i>>4)&7)*100/8);
            CHECK(codes[2]==unsigned(options.Interruptable) && codes[3]==(i*19&255));
            unsigned short words[8];
            memcpy(words,codes+4,sizeof words);
            CHECK(words[0]==(unsigned short)options.LoopCount && words[1]==options.GainSendFaders);
            CHECK(words[2]==50+(i&15)*25 && words[3]==i && words[4]==i+7);
            CHECK(words[5]==(i&3)*65535/4);
            CHECK(words[6]==(i&64 ? 13 : 6) && words[7]==(i&128 ? 196 : 131));
            CHECK(host->Samples.m_count==1 && !other.m_pHelper->Samples.m_count);
            CSample* sample=host->Samples.m_data[0];
            CHECK(sample==drivers[0]->m_pSample && sample->m_pHost==host);
            CHECK(sample->m_format.m_length==bytes && sample->m_state==1 && !sample->m_references);
            CHECK(sample->ReadIntoBuffer(0,0)==-1 && !sample->IsStreamed());
            CHECK(!sample->GetStreamPosition() && !sample->GetHeaderSize());
            CHECK(sample->IsCompressed()==(long)desc.ContainsRiffEncoding);
            CHECK(driver->GetNumChannels()==(int)desc.NumChannels && driver->GetSampleRate()==(int)desc.SampleRate);
            CHECK(driver->GetApproxDurationInSecs()>0 && driver->CalculateNumBytesToHold16BitData()==int(bytes));
            unsigned offset=199,size=198;
            int result=driver->SyncLoad16BitData(output,offset,size);
            if(i&8) {
                CHECK(!result && !memcmp(output,data,bytes));
                CHECK(offset==(desc.ContainsRiffEncoding ? 5 : 0) && size==bytes-offset);
                expectedParses+=desc.ContainsRiffEncoding;
            } else CHECK(result==-1 && offset==199 && size==198);
            CHECK(!held && parses==expectedParses);
            CHECK(second->RemoveDriver(driver)==-1 && count==1 && host->Samples.m_count==1);
            if (i&4) CHECK(api->RemoveDriver(driver)==0);
            else {
                host->DeleteAllScripts();
                CHECK(!count && host->Samples.m_count==1);
                host->ClearAll();
            }
            CHECK(!held && !count && !host->Samples.m_count && unlinked==i+1);
        }
    }
    CHECK(posts==2 && parses==1024);
    printf("4096 playback and release cases, %u locks, %u chunk reads\n",locks,parses);
    puts("00c0e770_GROUP PASS");
    return 0;
}

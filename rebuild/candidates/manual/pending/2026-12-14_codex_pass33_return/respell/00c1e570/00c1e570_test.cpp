#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_SCRIPT_HOST_PLAY_STRUCT_PASS33
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include "libpk/CScriptHost.h"
FABLE_STATIC_ASSERT_AT(311, sizeof(CSample)==32);
FABLE_STATIC_ASSERT_AT(312, offsetof(CScriptHost,Drivers)==0x50);
FABLE_STATIC_ASSERT_AT(313, offsetof(CScriptHost,Samples)==0x2c);

#include "libpk/CStreamBlockReader.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;
#include <string.h>
void* __cdecl operator new[](unsigned int);
long __fastcall ReadChunkExtent_00c347b0(void*, void*, long*, long*);
long __fastcall DecodeAdpcmToPcm(CAudioFormat*, const void*, void*, unsigned long);
#define CHECK(e) do { if (!(e)) { printf("check failed at line %d\n",__LINE__); exit(1); } } while (0)
static CScriptHost* host;
static CSample* samples[8];
static CDriver* drivers[24];
static unsigned count,unlinked,released,freed,asked,lookups;
static CSample* last;
static void* pending;
inline CScriptHost::CScriptHost(void* source) : Owner(source),Samples(samples),SampleCount(0),Deferred(0) {}
inline CScriptHost::~CScriptHost() {}
inline void CScriptHost::Post() { abort(); }
inline long CScriptHost::GetEventCount() { abort(); return 0; }
inline void* CScriptHost::GetEventByIndex(unsigned long) { abort(); return 0; }
inline void CScriptHost::ClearEvents() { abort(); }
inline long CScriptHost::GetQueuedEvent(long,long*,long*) { abort(); return 0; }
inline bool CScriptHost::TryActivate(void*) { abort(); return false; }

inline CSample::~CSample() {}
inline CSoundPlayParameters::CSoundPlayParameters() { memset(this,0,sizeof(*this)); }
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

#ifndef FABLE_TEST_PLAYBACK_OWNERS
inline CDriver::CDriver(CSample* s,const CSoundPlayParameters& p) : m_pSample(s),Params(p) {}
inline CDriver::~CDriver() {}
#endif

static unsigned position, header, block, compressed, failure;
static unsigned entries, exits, copied, parsed, decoded, held;
static unsigned char data[8192];
static unsigned long sampleLength, codec, channels;
inline void CSample::UnknownSlot1() { abort(); }
inline void CSample::UnknownSlot3() { abort(); }
inline long CSample::CopyData(void* dest) {
    CHECK(held && dest==data);
    ++copied;
    if (failure==1) return -1;
    for (unsigned i=0;i<sizeof(data);++i) data[i]=(unsigned char)(i*17+5);
    return 0;
}
inline long CSample::IsCompressed() { return compressed; }
inline long CSample::GetHeaderSize() { return header; }
inline long CSample::GetStreamPosition() { return position; }
inline void CStreamBlockReader::Close() { abort(); }
inline bool CStreamBlockReader::Read(unsigned long,unsigned long,unsigned long,void*,CPooledResource*,long) { abort(); return false; }
inline unsigned long CStreamBlockReader::GetBlockSize() { return block; }
inline unsigned long __fastcall GetStreamBlockOffset(CStreamBlockReader* r,unsigned long p) {
    CHECK(r==host->Payload && p==position);
    return p % block;
}
inline long __fastcall GetStreamBlockTail(CStreamBlockReader* r,long p,long n) {
    CHECK(r==host->Payload && (unsigned)p==position && (unsigned)n==sampleLength);
    return (block-(p+n)%block)%block;
}

inline PKCCriticalSection::PKCCriticalSection() {}
inline PKCCriticalSection::~PKCCriticalSection() {}
PKCCriticalSection g_lock_0143bb14;
inline PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* p) : m_pSection(p) {
    CHECK(p==&g_lock_0143bb14 && !held);
    ++held; ++entries;
}
inline PKCProtectionInstance::~PKCProtectionInstance() {
    CHECK(m_pSection==&g_lock_0143bb14 && held==1);
    --held; ++exits;
}
static unsigned prefix() { return host->Payload ? position%block : 0; }
static unsigned tail() { return host->Payload ? (block-(position+sampleLength)%block)%block : 0; }
static unsigned pcmBytes(unsigned n) {
    unsigned perBlock=(codec ? 36 : 2)*channels;
    unsigned expanded=(n/perBlock)*(codec ? 128 : 2)*channels;
    return expanded>n ? expanded : n;
}
inline unsigned long CAudioFormat::BytesToSamples(unsigned long n) {
    CHECK(m_channels==channels && m_length==n && m_codec==codec);
    return n/((codec ? 36 : 2)*channels)*(codec ? 64 : 1)*channels;
}
inline unsigned long CAudioFormat::SamplesToBytes(unsigned long n) {
    CHECK(m_sampleRate==44100 && m_channels==channels && !m_length && !m_loopStart && !m_loopEnd && !m_codec);
    return n*2;
}
inline float CAudioFormat::BytesToSeconds(unsigned long n) {
    CHECK(n==m_length && n==sampleLength);
    return float(n)/float(m_sampleRate);
}
inline long __fastcall ReadChunkExtent_00c347b0(void* p,void* size,long* start,long* n) {
    CHECK(held && p==data+header+prefix() && (unsigned long)size==sampleLength-header);
    ++parsed;
    if (failure==2) return -1;
    *start=5; *n=sampleLength-header-5;
    return 1;
}
inline long __fastcall DecodeAdpcmToPcm(CAudioFormat* f,const void* src,void* dst,unsigned long capacity) {
    unsigned skip=header+(compressed ? 5 : 0), n=sampleLength-skip;
    CHECK(held && dst==data && src!=dst && f->m_length==n && capacity==pcmBytes(n));
    CHECK(!memcmp(src,data+prefix()+skip,n));
    ++decoded;
    f->m_length=capacity;
    return failure==3 ? -1 : 0;
}
#ifndef FABLE_TEST_PLAYBACK_OWNERS
inline int CDriver::CalculateNumBytesToHold16BitData() { abort(); return 0; }
inline int CDriver::SyncLoad16BitData(void*,unsigned int&,unsigned int&) { abort(); return 0; }
inline int CDriver::GetNumChannels() { abort(); return 0; }
inline float CDriver::GetApproxDurationInSecs() { abort(); return 0; }
inline long CSample::GetStreamBlockPrefix() { return prefix(); }
inline long CSample::GetStreamBlockPadding() { return tail(); }
inline unsigned long CAudioFormat::GetPCMBufferSize() { return pcmBytes(m_length); }
inline float CAudioFormat::GetApproxDurationInSecs() { return float(m_length)/float(m_sampleRate); }
#endif

int main()
{
    CScriptHost h(0);
    host=&h;
    CStreamBlockReader reader;
    CSample sample;
    sample.m_pHost=host;
    CSoundPlayParameters params;
    CDriver driver(&sample,params);
    LHA::CDriver* api=&driver;
    CHECK(api!=0);

    {
        PKCProtectionInstance scope(&g_lock_0143bb14);
        CHECK(held==1);
    }
    CHECK(entries==1 && exits==1);
    entries=exits=0;
    CHECK(&DecodeAdpcmToPcm && &ReadChunkExtent_00c347b0);
    CHECK(&GetStreamBlockOffset && &GetStreamBlockTail);
    CHECK(&CAudioFormat::BytesToSamples && &CAudioFormat::SamplesToBytes && &CAudioFormat::BytesToSeconds);
    CHECK(&CAudioFormat::GetPCMBufferSize && &CAudioFormat::GetApproxDurationInSecs);
    CHECK(&CSample::GetStreamBlockPrefix && &CSample::GetStreamBlockPadding);
    for (unsigned i=0;i<4096;++i) {
        h.Payload=i&1 ? &reader : 0;
        compressed=(i>>1)&1;
        codec=(i>>2)%3;
        failure=(i>>4)&3;
        block=1+(i*17)%203;
        position=(i*71)%10007;
        header=(i>>3)%41;
        sampleLength=header+5+(i*193)%1700;
        channels=1+i%6;
        unsigned rate=8000+(i*11)%40000;
        CAudioFormat& f=sample.m_format;
        f.m_length=sampleLength;
        f.m_channels=(unsigned short)channels;
        f.m_sampleRate=rate;
        f.m_codec=(unsigned short)codec;
        f.m_loopStart=43; f.m_loopEnd=93;
        float duration=float(sampleLength)/float(rate);
        CHECK(duration>0);
        CHECK(api->GetSampleRate()==int(rate));
#ifdef FABLE_TEST_PLAYBACK_OWNERS
        CHECK(api->CalculateNumBytesToHold16BitData()==int(pcmBytes(sampleLength)+prefix()+tail()));
        unsigned offset=8500, size=9500;
        copied=parsed=decoded=0;
        int result=api->SyncLoad16BitData(data,offset,size);
        bool read=failure!=1, chunk=read && compressed;
        bool valid=read && !(chunk && failure==2), convert=valid && codec;
        bool success=valid && !(convert && failure==3);
        unsigned length=sampleLength-header-(compressed ? 5 : 0);
        CHECK(result==(success ? 0 : -1));
        CHECK(copied==1 && parsed==unsigned(chunk) && decoded==unsigned(convert));
        CHECK(offset==(!read ? 8500 : convert ? 0 : header+prefix()+(valid && compressed ? 5 : 0)));
        CHECK(size==(!success ? 9500 : convert ? pcmBytes(length) : length));
        CHECK(api->GetNumChannels()==int(channels));
        CHECK(api->GetApproxDurationInSecs()==duration);
        CHECK(sample.GetStreamBlockPrefix()==long(prefix()));
        CHECK(sample.GetStreamBlockPadding()==long(tail()));
        CHECK(f.GetPCMBufferSize()==pcmBytes(sampleLength));
        { float actual=f.GetApproxDurationInSecs(); CHECK(actual==duration); }
#endif
        CHECK(!held && entries==exits && f.m_length==sampleLength);
    }
#ifdef FABLE_TEST_PLAYBACK_OWNERS
    CHECK(entries==5*4096 && count==1 && drivers[0]==&driver);
#else
    CHECK(entries==1*4096);
#endif
    puts("00c1e570_TEST PASS 4096 playback cases");
    return 0;
}

#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_STREAM_SAMPLE_BLOCKS_PASS33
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


static unsigned block, calls;
inline void CSample::UnknownSlot1() { abort(); }
inline void CSample::UnknownSlot3() { abort(); }
inline long CSample::CopyData(void*) { abort(); return -1; }
inline long CSample::IsCompressed() { abort(); return 0; }
inline long CSample::GetHeaderSize() { abort(); return 0; }
inline long CSample::GetStreamPosition() { abort(); return 0; }
inline long CStreamedSample::GetStreamPosition() { return m_position; }
inline void CStreamBlockReader::Close() { abort(); }
inline bool CStreamBlockReader::Read(unsigned long,unsigned long,unsigned long,void*,CPooledResource*,long) { abort(); return false; }
inline unsigned long CStreamBlockReader::GetBlockSize() { ++calls; return block; }
#ifndef FABLE_TEST_REAL_BLOCK_MATH
inline unsigned long __fastcall GetStreamBlockOffset(CStreamBlockReader* r,unsigned long p) {
    CHECK(r==host->Payload);
    return p%block;
}
inline long __fastcall GetStreamBlockTail(CStreamBlockReader* r,long p,long n) {
    CHECK(r==host->Payload);
    return (block-(p+n)%block)%block;
}
#endif
#ifndef FABLE_TEST_STREAM_SAMPLE_OWNERS
inline long CSample::GetStreamBlockPrefix() { return GetStreamPosition()%block; }
inline long CSample::GetStreamBlockPadding() { return (block-(m_format.m_length+GetStreamPosition())%block)%block; }
inline unsigned long CStreamedSample::GetAlignedPosition() { return m_position/block*block; }

#endif
int main()
{
    CScriptHost h(0);
    CStreamBlockReader reader;
    h.Payload=&reader;
    host=&h;
    CStreamedSample s;
    s.m_pHost=&h;
    CHECK(&GetStreamBlockTail && &GetStreamBlockOffset);
    CHECK(&CSample::GetStreamBlockPrefix && &CSample::GetStreamBlockPadding);
    CHECK(&CStreamedSample::GetAlignedPosition);
    for (unsigned i=0;i<8192;++i) {
        block=1+(i%513);
        unsigned pos=i*271, length=i%17 ? (i*113)%5131 : 0;
        s.m_position=pos;
        s.m_format.m_length=length;
        const unsigned first=pos/block, last=(pos+length+block-1)/block;
        const unsigned span=(last-first)*block;
        const unsigned valid=pos+length-first*block;
        CHECK(valid<=span && span-valid<block);
        calls=0;
        CHECK(s.GetFirstBlock()==first);
#ifdef FABLE_TEST_STREAM_SAMPLE_OWNERS
        CHECK(s.GetAlignedPosition()==first*block);
        CHECK(s.GetPaddedSize()==span);
        CHECK(s.GetReadLength()==valid);
        CHECK(s.GetBlockCount()==last-first);
        CHECK(s.CSample::GetPaddedSize()==long(span));
#ifdef FABLE_TEST_REAL_BLOCK_MATH
        CHECK(calls==14);
#else
        CHECK(calls==2);
#endif
#else
        CHECK(calls==1);
#endif
        CHECK(s.m_position==pos && s.m_format.m_length==length);
    }
    puts("00c1d820_TEST PASS 8192 streamed sample cases");
    return 0;
}

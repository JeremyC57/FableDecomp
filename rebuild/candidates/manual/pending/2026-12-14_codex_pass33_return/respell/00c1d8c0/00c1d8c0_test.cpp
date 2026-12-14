#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_STREAM_SAMPLE_READ_PASS33
#include "libpk/CStreamBuffer.h"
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

// Same two fields as the previous dispatch owner. The specific source type
// and meaning of the option word remain unknown.
struct CModeSource {
    unsigned char Unrecovered00[0x7b4];
    long m_mode;
};
struct CModeOwner {
    unsigned char Unrecovered00[0x38];
    CModeSource* m_pSource;
};
#define FABLE_RETAIL_LIBPK_STREAM_BUFFER_PASS22
#include "libpk/CSoundEventManager.h"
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
inline long CSample::ReadIntoBuffer(CSoundEventManager*, CStreamBuffer*) { abort(); return -1; }
inline void CSample::UnknownSlot3() { abort(); }
inline long CSample::CopyData(void*) { abort(); return -1; }
inline long CSample::IsCompressed() { abort(); return 0; }
inline long CSample::GetHeaderSize() { abort(); return 0; }
inline long CSample::GetStreamPosition() { abort(); return 0; }
inline long CStreamedSample::GetStreamPosition() { return m_position; }
inline void CStreamBlockReader::Close() { abort(); }

static unsigned pos, length, reads;
static long mode;
static bool result;
static CStreamBuffer* request;
static void* area;
inline bool CStreamBlockReader::Read(unsigned long first,unsigned long n,unsigned long len,void* pool,void* context,long option) {
    CHECK(this==host->Payload && !reads && option==mode);
    CHECK(request==context && pool==area);
    CHECK(first==pos/block && n==(pos+length+block-1)/block-pos/block && len==length+pos%block);
    ++reads;
    return result;
}
inline unsigned long CStreamBlockReader::GetBlockSize() { ++calls; return block; }
inline void PKCHandleBasedMemoryPool::MoveResource(void*,long,void*,void*,unsigned long) { abort(); }
inline int PKCHandleBasedMemoryPool::CanMoveResource(void*,long) { abort(); return 0; }
inline void PKCHandleBasedMemoryPool::ValidateResource(void*) { abort(); }
#ifndef FABLE_TEST_NATIVE_STREAM_READ
inline void* CStreamBuffer::GetPoolData(CSoundEventManager* m) { return m->m_pool.Handles[m_handle]+1; }
inline unsigned long CStreamedSample::GetFirstBlock() { return m_position/block; }
inline unsigned long CStreamedSample::GetBlockCount() { return (m_position%block+m_format.m_length+block-1)/block; }
inline unsigned long CStreamedSample::GetReadLength() { return m_position%block+m_format.m_length; }
#endif
int main() {
    CSoundEventManager manager;
    CStreamBuffer buffer;
    request=&buffer;
    CHeader headers[16];
    CHeader* handles[16];
    for (unsigned j=0;j<16;++j) handles[j]=headers+j;
    manager.m_pool.Handles._Myfirst=handles;
    manager.m_pool.Handles._Mylast=manager.m_pool.Handles._Myend=handles+16;
    CModeSource source;
    CModeOwner owner;
    owner.m_pSource=&source;
    CScriptHost h(&owner);
    host=&h;
    CStreamBlockReader reader;
    CStreamedSample sample;
    sample.m_pHost=&h;
    CSample* base=&sample;
    CHECK(&CStreamBuffer::GetPoolData && &CStreamedSample::GetFirstBlock);
    CHECK(&CStreamedSample::GetBlockCount && &CStreamedSample::GetReadLength);
    for (unsigned i=0;i<8192;++i) {
        calls=reads=0;
        pos=sample.m_position=i*47;
        length=sample.m_format.m_length=i%11 ? (i*173)%5003 : 0;
        block=1+i%257;
        mode=source.m_mode=long(i)-4096;
        result=(i&1)!=0;
        buffer.m_handle=(i/3)%16;
        area=headers+buffer.m_handle+1;
        h.Payload=(i%3) ? &reader : 0;
        long status=base->ReadIntoBuffer(&manager,&buffer);
        CHECK(status==(result && h.Payload ? 0 : -1));
        CHECK(reads==(h.Payload ? 1u : 0u));
#ifdef FABLE_TEST_NATIVE_STREAM_READ
        CHECK(calls==reads*7);
#endif
    }
    puts("00c1d8c0_TEST PASS 8192 streamed buffer cases");
    return 0;
}

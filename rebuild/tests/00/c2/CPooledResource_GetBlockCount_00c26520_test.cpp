#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CPKVOICEPARAMS_POSITION_PASS23
#define FABLE_RETAIL_STREAMED_TYPED_MANAGER_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#include "libpk/CSoundEventManager.h"
#include "libpk/CPooledResource.h"

static void Check(bool condition, int line)
{
    if (!condition) { printf("stream request check failed at %d\n", line); exit(1); }
}
#define CHECK(value) Check((value), __LINE__)

CPKVoiceParams::CPKVoiceParams() {}
CSoundPosition::CSoundPosition() {}
CPooledResource::CPooledResource() {}
long* CPooledResource::GetIndexSlot() { return &m_id; }
void CPooledResource::ResetLevel(CSoundEventManager*) { abort(); }
void CPooledResource::SetUserGain(CSoundEventManager*,float) { abort(); }
void CPooledResource::SetPlaybackParameter(CSoundEventManager*,float) { abort(); }
void CPooledResource::ResetPlaybackState(CSoundEventManager*) { abort(); }
void CPooledResource::Set3DPosition(CSoundEventManager*,const CSoundPosition&) { abort(); }
void CPooledResource::SetPositionParameters(CSoundEventManager*,float,float) { abort(); }
void CPooledResource::ApplyPan(CSoundEventManager*,float) { abort(); }
bool CPooledResource::GetPositionFlag(CSoundEventManager*) { abort(); }
CPooledResource::~CPooledResource() {}
static CPooledResource* current;
static CStreamBlockReader* selected;
static unsigned long divisor;
static unsigned calls;
void CStreamBlockReader::Close() { abort(); }
bool CStreamBlockReader::Read(unsigned long, unsigned long, unsigned long, void*, CPooledResource*, long) { abort(); return false; }
unsigned long CStreamBlockReader::GetBlockSize()
{
    CHECK(this == selected && current);
    ++calls;
    current->m_key = 1;
    current->m_offset = 87;
    current->m_size = 2;
    current->m_tail = 3;
    return divisor;
}
template<class T>void PKCTRList<T>::MorphToArray(){abort();}
template<class T>void PKCTRList<T>::MorphToTree(){abort();}
template<class T>T*PKCTRList<T>::Find(const T*){abort();return 0;}
template<class T>void PKCTRList<T>::Remove(T*){abort();}
template<class T>void PKCTRList<T>::ForEach(void*){abort();}
template<class T>T*PKCTRList<T>::GetFirst(){abort();return 0;}
template<class T>T*PKCTRList<T>::GetLast(){abort();return 0;}
template<class T>T*PKCTRList<T>::GetItemByIndex(long){abort();return 0;}
template<class T>void PKCTRList<T>::Reserve(long){abort();}
template<class T>long PKCTRList<T>::GetCount(){abort();return 0;}
template<class T> void PKCTRList<T>::Add(T*) { abort(); }
int CStreamBankLookup::IsEqual(const void*,const void*)const { abort(); }
int CStreamBankLookup::IsLess(const void*,const void*)const { abort(); }
int CStreamBankLookup::IsKeyEqual(const void*,const void*)const { abort(); }
int CStreamBankLookup::IsKeyLess(const void*,const void*)const { abort(); }
void CStreamBankLookup::TransferAllFrom(CStreamBankLookup*) { abort(); }
CStreamBankLookup::CStreamBankLookup():PKCTRList<void>(0){}
void* CStreamBankLookup::FindByKey(const void*) { abort(); return 0; }

int main()
{
    CStreamBlockReader reader;
    CStreamSoundBank bank;
    bank.m_pStream = selected = &reader;
    CPooledResource request;
    current = &request;
    request.m_pBank = &bank;
    const unsigned long seeds[] = {0, 1, 13, 29, 0x80000001ul, 0xfffffffeul};
    const unsigned long blocks[] = {1, 2, 3, 17, 4096, 0x80000000ul};
    unsigned count = 0;
    for (unsigned i = 0; i < 6; ++i)
        for (unsigned j = 0; j < 6; ++j)
            for (unsigned k = 0; k < 6; ++k)
                for (unsigned b = 0; b < 6; ++b) {
                    const unsigned long key = seeds[i], offset = seeds[j], size = seeds[k];
                    const unsigned long tail = seeds[(i+j+k)%6];
                    request.m_key = key; request.m_offset = offset;
                    request.m_tail = tail; request.m_size = size;
                    divisor = blocks[b]; calls = 0;
                    const unsigned long expected = (tail + offset + size) / divisor;
                    CHECK(request.GetBlockCount() == expected);
                    CHECK(calls == 1 && request.m_key == 1 && request.m_offset == 87);
                    ++count;
                }
    printf("00c26520_TEST PASS (%u cases)\n", count);
    return 0;
}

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

static CSoundEventManager* activeManager;
static CPooledResource* activeRequest;
static unsigned callbacks;
template<class T>void PKCTRList<T>::Add(T* item) {
    CHECK((void*)this == (void*)&activeManager->m_events && (void*)item == (void*)activeRequest);
    CHECK(activeRequest->m_state == 1);
    ++callbacks;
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
void CSoundEventManager::AddToWorld(void*) { abort(); }
void CSoundEventManager::SetMember888(long) { abort(); }
void CSoundEventManager::EnableHRTFHemisphereMirroring(bool) { abort(); }
void CSoundEventManager::SetMember7cc(long) { abort(); }
void* CSoundEventManager::GetWorldSelection() { abort(); }
void* CSoundEventManager::FindInWorld(void*) { abort(); }
void CSoundEventManager::SetMember884(unsigned char) { abort(); }
void CSoundEventManager::SetWorldGain(float) { abort(); }
float CSoundEventManager::GetWorldGain() { abort(); }
int CSoundEventManager::SetOutputConfig(LHA::CEngine::EOutputConfigs) { abort(); }
int CSoundEventManager::IsWorldRunning() { abort(); }
long CSoundEventManager::SetWorldState(void*) { abort(); }
void CSoundEventManager::SetListenerFrame(const CSoundPosition*,const CSoundPosition*,const CSoundPosition*) { abort(); }
void CSoundEventManager::SetListenerPosition(const CSoundPosition*) { abort(); }
int CSoundEventList::IsEqual(const void*,const void*)const { abort(); }
int CSoundEventList::IsLess(const void*,const void*)const { abort(); }
int CSoundEventList::IsKeyEqual(const void*,const void*)const { abort(); }
int CSoundEventList::IsKeyLess(const void*,const void*)const { abort(); }
void CSoundEventList::TransferAllFrom(CSoundEventList*) { abort(); }
CSoundEvent* CSoundEventList::FindByKey(const CSampleRef*) { abort(); }
int CSoundEventSet::IsEqual(const void*,const void*)const { abort(); }
int CSoundEventSet::IsLess(const void*,const void*)const { abort(); }
int CSoundEventSet::IsKeyEqual(const void*,const void*)const { abort(); }
int CSoundEventSet::IsKeyLess(const void*,const void*)const { abort(); }
void CHandleBasedMemoryPool_012b4098::MoveResource(void* resource, long handle, void* from, void* to, unsigned long size) { abort(); }
int CHandleBasedMemoryPool_012b4098::CanMoveResource(void* resource, long handle) { abort(); }
void CHandleBasedMemoryPool_012b4098::ValidateResource(void* resource) { abort(); }
CSoundEventList::CSoundEventList():PKCTRList<CSoundEvent>(0){}
CSoundEventSet::CSoundEventSet():PKCTRList<CPooledResource>(0){}

long CSoundEventManager::PlayStreamed(CStreamSoundBank*,long,unsigned long,const Input*) { abort(); return -1; }
int main()
{
    CSoundEventManager manager;
    CPooledResource request;
    activeManager = &manager; activeRequest = &request;
    unsigned cases = 0;
    for (unsigned v = 0; v < 1024; ++v) {
        const short oldState = (short)(v * 67u);
        request.m_state = oldState; request.m_flag = (short)(v - 512);
        request.m_id = (long)(0x80000000ul + v); callbacks = 0;
        request.Activate(&manager);
        CHECK(callbacks == 1 && request.m_state == 1 && request.m_flag == (short)(v - 512));
        CHECK(request.m_id == (long)(0x80000000ul + v));
        ++cases;
    }
    printf("00c26560_TEST PASS (%u cases)\n", cases);
    return 0;
}

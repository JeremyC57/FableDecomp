// Leaf: ?Play@CSoundEvent@@QAEXPAUCSoundEventManager@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: libpk event playback. See PROOF.md.
#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#define FABLE_RETAIL_STREAM_SAMPLE_BLOCKS_PASS33
#define FABLE_RETAIL_STREAM_SAMPLE_READ_PASS33
#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#define FABLE_RETAIL_EVENT_ATTACH_SAMPLE_PASS33
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREE_P50
#define FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#define FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
#define FABLE_RETAIL_EVENT_RESUME_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundEventGroup.h"
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#include "libpk/CSoundEventManager.h"
FABLE_STATIC_ASSERT(offsetof(CSoundEventManager,m_events)==0x2c);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,WaitingForData)==0x108);
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include "libpk/CCustomDriver.h"
#include "libpk/CStreamBuffer.h"
FABLE_STATIC_ASSERT(offsetof(CStreamCompletionHandler,Owner)==4);
FABLE_STATIC_ASSERT(offsetof(CStreamBuffer,LoadSuccess)==0x16);
FABLE_STATIC_ASSERT(offsetof(CSample,m_state)==0x1c);
FABLE_STATIC_ASSERT(offsetof(CStreamBuffer,m_state)==0x14);
FABLE_STATIC_ASSERT(offsetof(CStreamBuffer,m_format)==0x18);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,CachedBuffers)==0x258);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,LoadingBuffers)==0x2e8);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,UseStamp)==0x330);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,Pool)==0x334);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,CachedBuffers)==0x258);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,WaitingForPlayer)==0x138);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,WaitingForMemory)==0x168);

void CSoundEvent::Play(CSoundEventManager* manager)
{
    CheckState(1);
    if (Sample.GetSample()->m_state == 0) {
        Stop(manager);
        return;
    }
    if (Sample.GetSample()->m_state == 2) {
        WaitForData(manager);
        return;
    }
    CSample* sample = Sample.GetSample();
    CStreamBuffer* cached = manager->m_events.CachedBuffers.FindBySample(&sample);
    if (cached) {
        CPhysicalPlayer* player = manager->GetPhysicalPlayer(Priority);
        if (player)
            PlayPhysical(manager, cached, player);
        else
            WaitForPhysicalPlayer(manager, cached);
        return;
    }
    CSample* toSize = Sample.GetSample();
    long handle = manager->m_events.AllocateHandle(manager, toSize->GetPaddedSize(), Priority);
    if (handle < 0) {
        WaitForMemory(manager);
        return;
    }
    CStreamBuffer* buffer = new CStreamBuffer;
    CSample* toAttach = Sample.GetSample();
    buffer->Attach(manager, toAttach, handle, Priority);
    if (Sample.GetSample()->IsStreamed()) {
        if (Sample.GetSample()->ReadIntoBuffer(manager, buffer) < 0) {
            buffer->FinishLoading(manager, 0);
            buffer->Release(manager);
            delete buffer;
            Stop(manager);
            return;
        }
        Sample.GetSample()->m_state = 2;
        WaitForData(manager);
        return;
    }
    if (buffer->FinishLoading(manager, Sample.GetSample()->LoadData(manager, buffer) >= 0) < 0) {
        Sample.GetSample()->m_state = 0;
        buffer->Release(manager);
        delete buffer;
        Stop(manager);
        return;
    }
    CPhysicalPlayer* player = manager->GetPhysicalPlayer(Priority);
    if (player)
        PlayPhysical(manager, buffer, player);
    else
        WaitForPhysicalPlayer(manager, buffer);
}

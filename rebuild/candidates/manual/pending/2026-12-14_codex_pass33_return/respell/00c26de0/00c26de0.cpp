// Leaf: ?Process@CStreamCompletionHandler@@UAEXPAUCStreamBuffer@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: libpk method. See PROOF.md.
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
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;

void CStreamCompletionHandler::Process(CStreamBuffer* buffer)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    long result = buffer->FinishLoading(Owner, buffer->LoadSuccess);
    CSample* sample = buffer->m_pSample;
    if (sample) {
        sample->m_state = result >= 0;
        Owner->ResumeWaitingEvents(sample);
    }
    if (result < 0) {
        buffer->Release(Owner);
        delete buffer;
    }
}

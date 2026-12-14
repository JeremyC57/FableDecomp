// Leaf: ?FindWaitingForData@CSoundEventSet@@QAEPAVCSoundEvent@@PAUCSample@@@Z
// Flags: /O2 /Oy /W3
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

CSoundEvent* CSoundEventSet::FindWaitingForData(CSample* sample)
{
    CSample* key = sample;
    return WaitingForData.FindBySample(&key);
}

// Leaf: ?Play@CSoundEventManager@@QAEJJJPBUCPKVoiceParams@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: retain the shared ambient ABI and pass the original driver payload to StartEvent.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#include "libpk/CPKVoiceParams.h"
#include "libpk/CCustomDriver.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCProtectionInstance.h"
#include <string.h>
extern PKCCriticalSection g_lock_0143bb14;
FABLE_STATIC_ASSERT(offsetof(CSoundEvent,Index)==12);

long CSoundEventManager::Play(long sound,long flags,const CPKVoiceParams* params)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    CSoundEvent* event=StartEvent(reinterpret_cast<CDriver*>(sound),flags,params,0);
    long handle=event ? event->Index : -1;
    return handle;
}

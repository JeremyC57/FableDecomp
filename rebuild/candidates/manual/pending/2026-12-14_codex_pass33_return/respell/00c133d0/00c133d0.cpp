// Leaf: ?PlayEvent@CSoundEventManager@@UAEHABVCET@LHA@@ABVCEventPlayOptions@3@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: libpk manager and event types follow the list, voice and driver operations.
#define FABLE_RETAIL_EVENT_LIST_PLAY_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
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
FABLE_STATIC_ASSERT(offsetof(CSoundEventManager,m_events)==0x2c);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,ActiveGroups)==0xd8);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,Groups)==0x318);
FABLE_STATIC_ASSERT(offsetof(CSoundEventManager,m_nextId)==0x88c);

int CSoundEventManager::PlayEvent(const LHA::CET& event,const LHA::CEventPlayOptions& options)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    CObject_00c196a0* source = Owner->EventMap->Find(reinterpret_cast<const SObjectKey_00c196a0*>(&event));
    if (!source)
        return -1;
    return PlaySoundList(source,options);
}

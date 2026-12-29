// Leaf: ?PlaySoundList@CSoundEventManager@@QAEJPAVCNamedEntry@@PBUCPKVoiceParams@@@Z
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
extern PKCCriticalSection g_soundSystemLock;
FABLE_STATIC_ASSERT(offsetof(CSoundEventManager,m_events)==0x2c);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,ActiveGroups)==0xd8);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,Groups)==0x318);
FABLE_STATIC_ASSERT(offsetof(CSoundEventManager,m_nextId)==0x88c);

long CSoundEventManager::PlaySoundList(CNamedEntry* source,const CPKVoiceParams* params)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    CSoundEvent* last=0;
    for (unsigned long index=0; index<source->GetList()->GetSubEventCount(); ++index) {
        if (!source->GetList()->GetVariationCount(index))
            continue;
        CSoundEvent* event=StartEvent(source->GetList()->GetItem(index),0,params,0);
        if (!event)
            continue;
        if (last) {
            if (!last->Group) {
                CSoundEventGroup* group=m_events.AllocateGroup();
                group->Initialise(this,m_nextId++,last);
            }
            last->Group->AddMember(event);
        }
        last=event;
    }
    if (!last)
        return -1;
    if (!last->Group)
        return last->Index;
    return last->Group->Index;
}

#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <string.h>
#include <stdio.h>
#define FABLE_RETAIL_LIBPK_ACQUIRE_EVENT_PASS33
#define FABLE_RETAIL_CSOUNDEVENTSET_EVENTPOOL
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_C3DVECTOR
#include "libpk/CPKVoiceParams.h"
#include "libpk/CSoundEventManager.h"
FABLE_STATIC_ASSERT(offsetof(CSoundEventManager,m_events)==0x2c);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,Events)==0x30);
FABLE_STATIC_ASSERT(offsetof(CSoundEventManager,m_nextId)==0x88c);

namespace {
union Host { double align; unsigned char bytes[sizeof(CSoundEventManager)]; } host;
CSoundEventManager* manager=reinterpret_cast<CSoundEventManager*>(host.bytes);
CSoundEventSet* events=&manager->m_events;
union Record {double align; unsigned char bytes[0xb4];} objects[8];
CSoundEvent* slot(unsigned i) { return reinterpret_cast<CSoundEvent*>(&objects[i]); }
void* dispatch[2];
typedef PKCFrallocStatic<CSoundEvent> Pool;
void setup() {
    memset(&host,0,sizeof(host));
    *reinterpret_cast<void***>(&events->Events)=dispatch;
}
int calls;
CSoundEvent* expected;
CSoundEvent* FABLE_FASTCALL take(Pool* p,void*) {
    assert(p==&events->Events);
    ++calls;
    return expected;
}
}
int main() {
    setup();
    dispatch[1]=reinterpret_cast<void*>(take);
    for (unsigned i=0;i<8192;++i) {
        expected=(i&8)?slot(i&7):0;
        events->Events.AvailableCount=i;
        calls=0;
        assert(events->TakeFreeEvent()==expected);
        assert(calls==1 && events->Events.AvailableCount==i);
    }
    puts("00c21df0_TEST PASS 8192");return 0;
}

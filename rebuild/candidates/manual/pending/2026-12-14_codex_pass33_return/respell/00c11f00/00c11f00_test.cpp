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
unsigned sequence,step,requests,priority;
CSoundEvent* target;
void recordCall(unsigned code) {
    assert(step++<6);
    sequence=sequence*10+code;
}
CSoundEvent* FABLE_FASTCALL take(Pool* p,void*) {
    assert(p==&events->Events && requests<3);
    recordCall(1);
    unsigned which=requests++;
    return (p->AvailableCount & (1u<<which)) ? slot(which) : 0;
}
}
#ifndef FABLE_TEST_WITH_EVENT_SET
inline CSoundEvent* CSoundEventSet::TakeFreeEvent() {
    assert(this==events);
    return take(&Events,0);
}
#endif
inline void CSoundEventManager::UpdateItems() {assert(this==manager);recordCall(2);}
inline CSoundEvent* CSoundEventSet::FindItem(unsigned long key) {
    assert(this==events && key==priority);
    recordCall(3);
    return target;
}
inline void CSoundEvent::Stop(CSoundEventManager* m) {
    assert(m==manager && this==target && target);recordCall(4);
}
template<class T> void require(T member) { assert(member!=0); }
int main() {
    require(&CSoundEventManager::UpdateItems);require(&CSoundEventSet::FindItem);
    require(&CSoundEventSet::TakeFreeEvent);require(&CSoundEvent::Stop);
    setup();
    dispatch[1]=reinterpret_cast<void*>(take);
    for (unsigned i=0;i<16384;++i) {
        priority=(i>>4)*0x401003u;
        target=(i&8)?slot(7):0;
        events->Events.AvailableCount=i&7;
        step=sequence=requests=0;
        CSoundEvent* result=manager->AcquireEvent(priority);
        if(i&1) assert(result==slot(0) && sequence==1);
        else if(i&2) assert(result==slot(1) && sequence==121);
        else {
            assert(result==((i&4)?slot(2):0));
            assert(sequence==unsigned(target?121341:12131));
        }
    }
    puts("00c11f00_TEST PASS 16384");return 0;
}

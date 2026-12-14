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
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#include <assert.h>

union EventImage { unsigned long align; unsigned char bytes[sizeof(CSoundEvent)]; };
union ManagerImage { unsigned long align; unsigned char bytes[sizeof(CSoundEventManager)]; };
static ManagerImage managerImage;
static CSoundEventManager* owner;
static CSample* expected;
static EventImage objects[16];
static CSoundEvent* item(unsigned i) { assert(i<16); return reinterpret_cast<CSoundEvent*>(objects[i].bytes); }
static unsigned complete, total, finds, depth, enters, leaves;
template<class T> void keep(T p) { if (!p) abort(); }

struct Queue {
    virtual void invalid0() { abort(); }
    virtual void invalid1() { abort(); }
    virtual void invalid2() { abort(); }
    virtual void invalid3() { abort(); }
    virtual void invalid4() { abort(); }
    virtual void invalid5() { abort(); }
    virtual void invalid6() { abort(); }
    virtual void invalid7() { abort(); }
    virtual void invalid8() { abort(); }
    virtual void invalid9() { abort(); }
    virtual void invalid10() { abort(); }
    virtual void invalid11() { abort(); }
    virtual void invalid12() { abort(); }
    virtual void invalid13() { abort(); }
    virtual void invalid14() { abort(); }
    virtual void invalid15() { abort(); }
    virtual void invalid16() { abort(); }
    virtual CSoundEvent* find(CSample** key) {
        assert(this==reinterpret_cast<Queue*>(&owner->m_events.WaitingForData));
        assert(key && *key==expected);
        *key=0;
        assert(complete==finds);
        ++finds;
        return complete==total ? 0 : item(complete);
    }
};

int main()
{
    owner=reinterpret_cast<CSoundEventManager*>(managerImage.bytes);
    new (&owner->m_events.WaitingForData) Queue;
    ManagerImage before=managerImage;
    for (unsigned i=0;i<8192;++i) {
        expected=(i&32) ? reinterpret_cast<CSample*>(&before) : 0;
        finds=complete=(i&15);
        total=complete+((i>>4)&1);
        CSoundEvent* result=owner->m_events.FindWaitingForData(expected);
        assert(result==(total==complete ? 0 : item(complete)));
        assert(finds==complete+1 && !memcmp(&before,&managerImage,sizeof(before)));
    }
    puts("00c21ee0_TEST PASS");
    return 0;
}

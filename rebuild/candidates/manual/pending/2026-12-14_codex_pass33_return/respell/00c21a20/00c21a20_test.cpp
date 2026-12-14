#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
#define FABLE_RETAIL_EVENT_RESUME_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "libpk/CSoundEventGroup.h"
#include "fable_assert.h"

static CSoundEvent* current;
static CSoundEventManager* caller;
static unsigned calls;
inline void CSoundEvent::StopWaitingForData(CSoundEventManager* owner) {
    if (this!=current || owner!=caller || calls!=0 || State!=2) abort();
    State=1;
    ++calls;
}
inline void CSoundEvent::Play(CSoundEventManager* owner) {
    if (this!=current || owner!=caller || calls!=1 || State!=1) abort();
    State=3;
    ++calls;
}
template<class T> static void keepMember(T p) { if (!p) abort(); }

union EventImage { unsigned long align; unsigned char bytes[sizeof(CSoundEvent)]; };
int main() {
    EventImage image;
    CSoundEvent* event=reinterpret_cast<CSoundEvent*>(image.bytes);
    keepMember(&CSoundEvent::StopWaitingForData);
    keepMember(&CSoundEvent::Play);
    current=event;
    for (unsigned i=0;i<4096;++i) {
        memset(&image,i,sizeof(image));
        event->State=2;
        EventImage expected=image;
        reinterpret_cast<CSoundEvent*>(expected.bytes)->State=3;
        calls=0;
        caller=(i&1) ? reinterpret_cast<CSoundEventManager*>(&expected) : 0;
        event->ResumeAfterData(caller);
        if (calls!=2 || memcmp(&image,&expected,sizeof(image))) abort();
    }
    puts("00c21a20_TEST PASS");
    return 0;
}

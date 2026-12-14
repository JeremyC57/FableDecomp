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


union EventImage { unsigned long align; unsigned char bytes[sizeof(CSoundEvent)]; };
int main() {
    EventImage image;
    CSoundEvent* event=reinterpret_cast<CSoundEvent*>(image.bytes);
    for (unsigned i=0;i<=65535;++i) {
        memset(&image,i,sizeof(image));
        event->State=(unsigned short)i;
        EventImage before=image;
        if (event->IsPlayingVirtual()!=long(i==5) || memcmp(&before,&image,sizeof(image))) abort();
    }
    puts("00c207a0_TEST PASS");
    return 0;
}

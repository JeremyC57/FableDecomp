// Leaf: ?ResumeAfterData@CSoundEvent@@QAEXPAUCSoundEventManager@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk state call. See PROOF.md.
#define FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
#define FABLE_RETAIL_EVENT_RESUME_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "libpk/CSoundEventGroup.h"
#include "fable_assert.h"

#pragma auto_inline(off)
void CSoundEvent::CheckState(long expected)
{
    switch (State) {
    case 0:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 0);
        break;
    case 1:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 1);
        break;
    case 2:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 2);
        break;
    case 3:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 3);
        break;
    case 4:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 4);
        break;
    case 5:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 5);
        break;
    case 6:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 6);
        break;
    }
}
#pragma auto_inline(on)
void CSoundEvent::ResumeAfterData(CSoundEventManager* manager)
{
    CheckState(2);
    StopWaitingForData(manager);
    Play(manager);
}

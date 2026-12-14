// Leaf: ?Set3DPosition@CSoundEvent@@QAEXABUCSoundPosition@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: event tracking and dirty flags. See PROOF.md.
#include "rebuild_abi.h"
#define FABLE_RETAIL_LIBPK_TRACKED_POSITION_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundEventGroup.h"
FABLE_STATIC_ASSERT(offsetof(CSoundEvent,Dirty)==0xa8);
FABLE_STATIC_ASSERT(offsetof(CSoundEvent,State)==0xac);

void CSoundEvent::Set3DPosition(const CSoundPosition& position)
{
    CheckState(-1);
    if (PositionHolder.Set3DPosition(position))
        Dirty |= 6;
}

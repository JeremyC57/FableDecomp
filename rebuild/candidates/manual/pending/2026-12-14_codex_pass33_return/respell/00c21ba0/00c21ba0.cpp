// Leaf: ??0CSoundEvent@@QAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundEventGroup.h"

CSoundEvent::CSoundEvent()
    : Group(0), Next(0), PhysicalPlayer(0), Channel(0), Dirty(0), State(0)
{
    CheckState(0);
}

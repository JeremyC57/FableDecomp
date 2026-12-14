// Leaf: ?GetPan@CQuadHolder@@QBEMXZ
// Flags: /O2 /Oy /W3
// Descriptive: libpk event playback. See PROOF.md.
#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#include "libpk/CSoundPosition.h"
#include <stddef.h>
FABLE_STATIC_ASSERT(offsetof(CQuadHolder,m_pan)==0x28);

float CQuadHolder::GetPan() const
{
    return m_pan;
}

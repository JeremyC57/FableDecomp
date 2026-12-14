//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c345f0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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

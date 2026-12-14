// Leaf: ?GetSample@CSampleRef@@QAEPAUCSample@@XZ
// Flags: /O2 /Oy /W3
// Descriptive: libpk event playback. See PROOF.md.
#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#include "libpk/CSampleRef.h"

CSample* CSampleRef::GetSample()
{
    return reinterpret_cast<CSample*>(Sample);
}

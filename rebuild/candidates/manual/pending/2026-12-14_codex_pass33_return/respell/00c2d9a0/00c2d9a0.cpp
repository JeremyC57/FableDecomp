// Leaf: ?GetApproxDurationInSecs@CAudioFormat@@QAEMXZ
// Flags: /O2 /Oy /W3
// Descriptive: private audio types inferred from the five LHA::CDriver slots, format arithmetic and stream alignment.
#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#include "libpk/CAudioFormat.h"

float CAudioFormat::GetApproxDurationInSecs()
{
    return BytesToSeconds(m_length);
}

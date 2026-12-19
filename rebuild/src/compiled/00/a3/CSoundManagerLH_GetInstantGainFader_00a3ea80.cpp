// CSoundManagerLH::GetInstantGainFader(unsigned long groupMask) -- the instantaneous gain send fader of the mask's lowest group (0 without a sound system)
// Leaf: ?GetInstantGainFader@CSoundManagerLH@@UAEMK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3EA80, 90 bytes, `ret 4`. Vtable 0x0129D2C4 slot 48. Callees: LHA::CSystem::GetMixer, LHA::CMixer::GetInstantaneousGainSendFader.
// Globals: 0.0f @ 0x0122DEDC.
#define FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM
#include "engine/CSoundManagerLH.h"

// The lowest set bit of a group mask (-1 for none): the scan the constructor 0x00A3EF00 also inlines.
static inline long LowestSetBit(unsigned long mask)
{
    for (unsigned long i = 0; i < 128; ++i)
        if (mask & (1 << i))
            return i;
    return -1;
}

float CSoundManagerLH::GetInstantGainFader(unsigned long groupMask)
{
    if (SoundSystem) {
        long fader = LowestSetBit(groupMask);
        return SoundSystem->GetMixer()->GetInstantaneousGainSendFader(fader);
    }
    return 0.0f;
}

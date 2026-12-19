// CSoundManagerLH::SetGainFader(unsigned long groupMask, float gain, float fadeTime) -- set the gain send fader of the mask's lowest group on the sound system's mixer
// Leaf: ?SetGainFader@CSoundManagerLH@@UAEXKMM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3E9D0, 72 bytes, `ret 0Ch`. Vtable 0x0129D2C4 slot 46. Callees: LHA::CSystem::GetMixer, LHA::CMixer::SetGainSendFader.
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

void CSoundManagerLH::SetGainFader(unsigned long groupMask, float gain, float fadeTime)
{
    if (SoundSystem) {
        long fader = LowestSetBit(groupMask);
        SoundSystem->GetMixer()->SetGainSendFader(fader, gain, fadeTime);
    }
}

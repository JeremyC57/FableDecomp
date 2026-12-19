// CSoundManagerLH::SetPitchFader(unsigned long groupMask, float pitch) -- set the pitch send fader of the mask's lowest group on the sound system's mixer
// Leaf: ?SetPitchFader@CSoundManagerLH@@UAEXKM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3E980, 68 bytes, `ret 8`. Vtable 0x0129D2C4 slot 45. Callees: LHA::CSystem::GetMixer, LHA::CMixer::SetPitchSendFader.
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

void CSoundManagerLH::SetPitchFader(unsigned long groupMask, float pitch)
{
    if (SoundSystem) {
        long fader = LowestSetBit(groupMask);
        SoundSystem->GetMixer()->SetPitchSendFader(fader, pitch);
    }
}

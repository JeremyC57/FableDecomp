// CSoundManagerLH::InitAtmos(CAtmosMap* map, float dampingWeight, float dampingDistance, long groupMask) -- enable the audio library's atmos system on the game's atmos map, set its SFX damping, and route every group of the mask through the general mixer configuration's gain fader sends
// Leaf: ?InitAtmos@CSoundManagerLH@@UAEXPAVCAtmosMap@CASoundManager@@MMJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3E850, 201 bytes, `ret 10h`. Vtable 0x0129D2C4 slot 36 (engine/CASoundManager.h; called by the CAtmosProcess ctor).
// Callees: LHA::CInitialiseAtmosOptions::CInitialiseAtmosOptions 0x00C087B0, operator new 0x00BFEA1A (a CGameMapInterface around the map,
// vtable 0x0129D288), LHA::CSystem::EnableAtmosSystem / GetAtmosSystem, LHA::CAtmosSystem::SetSFXDampingDistance / SetSFXDampingWeight /
// GetGeneralMixerConfiguration, LHA::CMixerConfiguration::SetGainFaderSend (FableWin TPI names).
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

void CSoundManagerLH::InitAtmos(CAtmosMap* map, float dampingWeight, float dampingDistance, long groupMask)
{
    if (SoundSystem) {
        LHA::CInitialiseAtmosOptions options;
        options.GameMap = new CGameMapInterface(map);
        SoundSystem->EnableAtmosSystem(options);
        SoundSystem->GetAtmosSystem()->SetSFXDampingDistance(dampingDistance);
        SoundSystem->GetAtmosSystem()->SetSFXDampingWeight(dampingWeight);
        unsigned long groups = groupMask;
        while (groups) {
            long group = LowestSetBit(groups);
            SoundSystem->GetAtmosSystem()->GetGeneralMixerConfiguration()->SetGainFaderSend(group, true);
            groups ^= 1 << group;
        }
    }
}

// CSoundManagerLH::SetReverbParameters(const CReverbParameters& parameters) -- copy the game's 21 reverb parameters into the audio library's block and hand it to the engine, when the sound system exists
// Leaf: ?SetReverbParameters@CSoundManagerLH@@UAEXABVCReverbParameters@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3E6A0, 191 bytes, `ret 4`. Vtable 0x0129D2C4 slot 29 (CAtmosProcess::ApplyReverbSettings).
// Callees: LHA::CSystem::GetEngine, LHA::CEngine::SetReverbParameters (+0x8C) on a stack LHA::CReverbParameters (84 bytes).
#define FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM
#include "engine/CSoundManagerLH.h"

void CSoundManagerLH::SetReverbParameters(const CReverbParameters& parameters)
{
    if (SoundSystem) {
        LHA::CReverbParameters reverb;
        for (int i = 0; i < 21; ++i)
            reverb.Parameters[i] = parameters.Parameters[i];
        SoundSystem->GetEngine()->SetReverbParameters(reverb);
    }
}

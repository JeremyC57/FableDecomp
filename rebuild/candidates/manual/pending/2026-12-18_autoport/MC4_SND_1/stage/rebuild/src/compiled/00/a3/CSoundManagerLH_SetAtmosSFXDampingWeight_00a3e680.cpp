// CSoundManagerLH::SetAtmosSFXDampingWeight(float weight) -- forward the atmos SFX damping weight to the atmos system, when the sound system exists
// Leaf: ?SetAtmosSFXDampingWeight@CSoundManagerLH@@UAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3E680, 24 bytes; the forwarded call is a tail jump. Vtable 0x0129D2C4 (CSoundManagerLH) slot named in
// engine/CASoundManager.h. Callees: LHA::CSystem::GetAtmosSystem() then the LHA interface slot (FableWin TPI names; engine/LHA_*.h).
#define FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM
#include "engine/CSoundManagerLH.h"

void CSoundManagerLH::SetAtmosSFXDampingWeight(float weight)
{
    if (SoundSystem)
        SoundSystem->GetAtmosSystem()->SetSFXDampingWeight(weight);
}

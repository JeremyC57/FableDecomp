// CSoundManagerLH::SetAtmosSFXDampingDistance(float distance) -- forward the atmos SFX damping distance to the atmos system, when the sound system exists
// Leaf: ?SetAtmosSFXDampingDistance@CSoundManagerLH@@UAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3E660, 24 bytes; the forwarded call is a tail jump. Vtable 0x0129D2C4 (CSoundManagerLH) slot named in
// engine/CASoundManager.h. Callees: LHA::CSystem::GetAtmosSystem() then the LHA interface slot (FableWin TPI names; engine/LHA_*.h).
#define FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM
#include "engine/CSoundManagerLH.h"

void CSoundManagerLH::SetAtmosSFXDampingDistance(float distance)
{
    if (SoundSystem)
        SoundSystem->GetAtmosSystem()->SetSFXDampingDistance(distance);
}

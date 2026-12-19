// CSoundManagerLH::SetAtmosMapBlendTime(float time) -- forward the atmos map blend time to the atmos system, when the sound system exists
// Leaf: ?SetAtmosMapBlendTime@CSoundManagerLH@@UAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3E620, 24 bytes; the forwarded call is a tail jump. Vtable 0x0129D2C4 (CSoundManagerLH) slot named in
// engine/CASoundManager.h. Callees: LHA::CSystem::GetAtmosSystem() then the LHA interface slot (FableWin TPI names; engine/LHA_*.h).
#define FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM
#include "engine/CSoundManagerLH.h"

void CSoundManagerLH::SetAtmosMapBlendTime(float time)
{
    if (SoundSystem)
        SoundSystem->GetAtmosSystem()->SetMapBlendTime(time);
}

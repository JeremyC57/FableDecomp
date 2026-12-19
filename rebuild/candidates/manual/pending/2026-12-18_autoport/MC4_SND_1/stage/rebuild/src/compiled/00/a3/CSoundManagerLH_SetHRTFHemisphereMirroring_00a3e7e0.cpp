// CSoundManagerLH::SetHRTFHemisphereMirroring(bool mirroring) -- forward the HRTF hemisphere mirroring switch to the engine (EnableHRTFHemisphereMirroring), when the sound system exists
// Leaf: ?SetHRTFHemisphereMirroring@CSoundManagerLH@@UAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3E7E0, 24 bytes; the forwarded call is a tail jump. Vtable 0x0129D2C4 (CSoundManagerLH) slot named in
// engine/CASoundManager.h. Callees: LHA::CSystem::GetEngine() then the LHA interface slot (FableWin TPI names; engine/LHA_*.h).
#define FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM
#include "engine/CSoundManagerLH.h"

void CSoundManagerLH::SetHRTFHemisphereMirroring(bool mirroring)
{
    if (SoundSystem)
        SoundSystem->GetEngine()->EnableHRTFHemisphereMirroring(mirroring);
}

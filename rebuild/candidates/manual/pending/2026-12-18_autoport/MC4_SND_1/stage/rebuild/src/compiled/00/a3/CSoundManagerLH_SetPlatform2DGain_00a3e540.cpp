// CSoundManagerLH::SetPlatform2DGain(float gain) -- forward the 2-D platform gain to the engine, when the sound system exists
// Leaf: ?SetPlatform2DGain@CSoundManagerLH@@UAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3E540, 24 bytes; the forwarded call is a tail jump. Vtable 0x0129D2C4 (CSoundManagerLH) slot named in
// engine/CASoundManager.h. Callees: LHA::CSystem::GetEngine() then the LHA interface slot (FableWin TPI names; engine/LHA_*.h).
#define FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM
#include "engine/CSoundManagerLH.h"

void CSoundManagerLH::SetPlatform2DGain(float gain)
{
    if (SoundSystem)
        SoundSystem->GetEngine()->SetPlatform2DGain(gain);
}

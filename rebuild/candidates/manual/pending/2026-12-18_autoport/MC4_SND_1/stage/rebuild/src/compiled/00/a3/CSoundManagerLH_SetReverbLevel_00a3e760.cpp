// CSoundManagerLH::SetReverbLevel(float level, float time) -- forward the reverb level and its fade time to the engine, when the sound system exists
// Leaf: ?SetReverbLevel@CSoundManagerLH@@UAEXMM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3E760, 27 bytes; the forwarded call is a tail jump. Vtable 0x0129D2C4 (CSoundManagerLH) slot named in
// engine/CASoundManager.h. Callees: LHA::CSystem::GetEngine() then the LHA interface slot (FableWin TPI names; engine/LHA_*.h).
#define FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM
#include "engine/CSoundManagerLH.h"

void CSoundManagerLH::SetReverbLevel(float level, float time)
{
    if (SoundSystem)
        SoundSystem->GetEngine()->SetReverbLevel(level, time);
}

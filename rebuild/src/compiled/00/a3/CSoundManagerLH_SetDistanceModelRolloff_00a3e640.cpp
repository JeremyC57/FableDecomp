// CSoundManagerLH::SetDistanceModelRolloff(float rolloff) -- forward the distance-model rolloff to the engine (SetRolloffCurve), when the sound system exists
// Leaf: ?SetDistanceModelRolloff@CSoundManagerLH@@UAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3E640, 24 bytes; the forwarded call is a tail jump. Vtable 0x0129D2C4 (CSoundManagerLH) slot named in
// engine/CASoundManager.h. Callees: LHA::CSystem::GetEngine() then the LHA interface slot (FableWin TPI names; engine/LHA_*.h).
#define FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM
#include "engine/CSoundManagerLH.h"

void CSoundManagerLH::SetDistanceModelRolloff(float rolloff)
{
    if (SoundSystem)
        SoundSystem->GetEngine()->SetRolloffCurve(rolloff);
}

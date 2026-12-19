// CSoundManagerLH::SetDiskFrontBufferCount(unsigned long count) -- forward the music disk front buffer count to the music system, when the sound system exists
// Leaf: ?SetDiskFrontBufferCount@CSoundManagerLH@@UAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3E5E0, 24 bytes; the forwarded call is a tail jump. Vtable 0x0129D2C4 (CSoundManagerLH) slot named in
// engine/CASoundManager.h. Callees: LHA::CSystem::GetMusicSystem() then the LHA interface slot (FableWin TPI names; engine/LHA_*.h).
#define FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM
#include "engine/CSoundManagerLH.h"

void CSoundManagerLH::SetDiskFrontBufferCount(unsigned long count)
{
    if (SoundSystem)
        SoundSystem->GetMusicSystem()->SetDiskFrontBufferCount(count);
}

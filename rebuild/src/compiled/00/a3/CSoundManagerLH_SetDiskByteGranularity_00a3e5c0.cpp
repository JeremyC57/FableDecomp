// CSoundManagerLH::SetDiskByteGranularity(unsigned long granularity) -- forward the music disk byte granularity to the music system, when the sound system exists
// Leaf: ?SetDiskByteGranularity@CSoundManagerLH@@UAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3E5C0, 24 bytes; the forwarded call is a tail jump. Vtable 0x0129D2C4 (CSoundManagerLH) slot named in
// engine/CASoundManager.h. Callees: LHA::CSystem::GetMusicSystem() then the LHA interface slot (FableWin TPI names; engine/LHA_*.h).
#define FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM
#include "engine/CSoundManagerLH.h"

void CSoundManagerLH::SetDiskByteGranularity(unsigned long granularity)
{
    if (SoundSystem)
        SoundSystem->GetMusicSystem()->SetDiskByteGranularity(granularity);
}

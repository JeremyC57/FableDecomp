// CSoundManagerLH::StopAllAtmos() -- give the audio library's atmos system an empty game map
// Leaf: ?StopAllAtmos@CSoundManagerLH@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3E920, 91 bytes. Vtable 0x0129D2C4 slot 42 (Anniversary name, engine/CASoundManager.h).
// Callees: LHA::CInitialiseAtmosOptions::CInitialiseAtmosOptions 0x00C087B0, operator new 0x00BFEA1A (8 bytes: a CGameMapInterface with
// no map, vtable 0x0129D288), LHA::CSystem::EnableAtmosSystem.
#define FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM
#include "engine/CSoundManagerLH.h"

void CSoundManagerLH::StopAllAtmos()
{
    if (SoundSystem) {
        LHA::CInitialiseAtmosOptions options;
        options.GameMap = new CGameMapInterface(0);
        SoundSystem->EnableAtmosSystem(options);
    }
}

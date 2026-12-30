// CSoundAtmosChannel::Update() -- step the ramp of the channel gain by one update period
// Leaf: ?Update@CSoundAtmosChannel@@QAEXXZ
#define FABLE_RETAIL_CRAMPEDPARAM_APPLYGAINTOFRAME
#define FABLE_RETAIL_CSOUNDSYSTEM_ATMOS_CLASS
#define FABLE_RETAIL_CSOUNDSYSTEM_TIMERUPDATE
#include "libpk/CSoundAtmos.h"
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#include "libpk/CSoundSystemOwner.h"

void CSoundAtmosChannel::Update()
{
    m_gain.Update(1000.0f / m_pAtmos->m_pSystem->m_pSoundSystem->UpdateRate);
}
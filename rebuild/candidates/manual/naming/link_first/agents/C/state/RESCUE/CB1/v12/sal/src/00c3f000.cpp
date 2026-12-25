// CSalMixerLimiter::Reset -- resets the six limiters
// Leaf: ?Reset@CSalMixerLimiter@@UAEXXZ
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, class CSalMixerLimiter); the class table 0x012B5BE0 holds this function in slot 1.
// Naming (kit C_SALTABS_1): the self was ?Reset@CLimitedMixBuffer@@UAEXXZ.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3F000, 35 bytes, thiscall, plain `ret`.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"

void CSalMixerLimiter::Reset()
{
    for (int i = 0; i < 6; ++i)
        m_limiter[i].Reset();
}

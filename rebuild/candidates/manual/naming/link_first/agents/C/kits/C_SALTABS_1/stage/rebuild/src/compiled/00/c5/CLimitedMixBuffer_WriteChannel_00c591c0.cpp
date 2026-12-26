// CSalMixerLimiter::GetFrame -- runs one channel plane through its limiter into the interleaved 16-bit output
// Leaf: ?GetFrame@CSalMixerLimiter@@UAEXPAFI@Z
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib: GetFrame of CSalMixerLimiter); it has one argument there, the channel is read from Fable.exe. Slot 10 of the class table 0x012B5BE0.
// Naming (kit C_SALTABS_1): the self was ?WriteChannel@CLimitedMixBuffer@@UAEXPAFK@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C591C0, 43 bytes (+ int3 padding), thiscall `ret 8`; slot 10 of the
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"

void CSalMixerLimiter::GetFrame(short* pOutput, unsigned int channel)
{
    m_limiter[channel].ProcessFrame(pOutput, m_nOutputChannels, m_mixBufs[channel], m_headroomBits);
}

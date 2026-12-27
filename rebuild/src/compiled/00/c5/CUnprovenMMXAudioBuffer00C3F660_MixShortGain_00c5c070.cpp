// CSalMixerLimiterMMX::MixFrame -- sixteen blocks of eight 16-bit samples through the MMX kernel
// Leaf: ?MixFrame@CSalMixerLimiterMMX@@UAEXPBFPAHG@Z
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, class CSalMixerLimiterMMX); the class table 0x012B5D40 holds this function in slot 3.
// Naming (kit C_SALTABS_1): the self was ?MixShortGain@CUnprovenMMXAudioBuffer_00C3F660@@UAEXPBFPAHG@Z.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"
void __cdecl ScaleAccumulate16MMX_00c5be20(const short* src, unsigned long count, long* dst, short gain);   // 0x00C5BE20

void CSalMixerLimiterMMX::MixFrame(const short* pInput, int* pOutput, unsigned short gain)
{
    ScaleAccumulate16MMX_00c5be20(pInput, 16, reinterpret_cast<long*>(pOutput), gain);
}

// CSalMixerLimiterSSE2::MixFrame -- 128 float samples through the SSE2 kernel
// Leaf: ?MixFrame@CSalMixerLimiterSSE2@@UAEXPBMPAH@Z
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, class CSalMixerLimiterSSE2); the class table 0x012B5DE0 holds this function in slot 8.
// Naming (kit C_SALTABS_1): the self was ?MixAddFloat@CVtable_012b5de0@@UAEXPBMPAJ@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5D490, 21 bytes (+ int3 padding), thiscall `ret 8` (`this` unused).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"
void AccumulateFloatBlockSSE2(float const*, long*);   // 0x00C5D2E0

void CSalMixerLimiterSSE2::MixFrame(const float* pInput, int* pOutput)
{
    AccumulateFloatBlockSSE2(pInput, reinterpret_cast<long*>(pOutput));
}

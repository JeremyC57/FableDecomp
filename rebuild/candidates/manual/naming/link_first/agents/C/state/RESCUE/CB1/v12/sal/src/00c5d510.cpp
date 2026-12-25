// CSalMixerLimiterSSE2::MixFrame -- sixteen blocks of eight 16-bit samples through the SSE2 kernel
// Leaf: ?MixFrame@CSalMixerLimiterSSE2@@UAEXPBFPAHG@Z
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, class CSalMixerLimiterSSE2); the class table 0x012B5DE0 holds this function in slot 3.
// Naming (kit C_SALTABS_1): the self was ?MixShortGain@CUnprovenSSEAudioBuffer_00C3F7B0@@UAEXPBFPAHG@Z.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"
namespace Row00c5d150 { void __cdecl ScaleAccumulate16(const short* src, unsigned long count, long* dst, short gain); }   // 0x00C5D150

void CSalMixerLimiterSSE2::MixFrame(const short* pInput, int* pOutput, unsigned short gain)
{
    Row00c5d150::ScaleAccumulate16(pInput, 16, reinterpret_cast<long*>(pOutput), gain);
}

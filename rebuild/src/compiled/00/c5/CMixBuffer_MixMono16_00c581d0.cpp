// CSalMixer::MixFrameMono(const short* pInput, const unsigned short* const gains) -- one mono frame to every output plane, each with its Q15 gain
// Leaf: ?MixFrameMono@CSalMixer@@QAEXPBFQBG@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C581D0, 61 bytes (+ int3 padding), thiscall `ret 8`.
// Identity: called by the software voice's ring block 0x00C5C360 for a one-channel source; GameCODA 2.10 SDK CODAApi.lib defines the symbol; it was CMixBuffer::MixMono16 (descriptive).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#define FABLE_RETAIL_CSALMIXER_DISCRETE_FRAMES
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"

void CSalMixer::MixFrameMono(const short* pInput, const unsigned short* const gains)
{
    for (unsigned int i = 0; i < m_nOutputChannels; ++i)
        MixFrame(pInput, m_mixBufs[i], gains[i]);
}

// CSalMixer::MixFrameMonoFade(const short* pInput, const unsigned short* const gains, const short* const steps) -- one mono frame to every output plane, gains changing by a step each sample
// Leaf: ?MixFrameMonoFade@CSalMixer@@QAEXPBFQBGQBF@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C58210, length 85 bytes (+ int3 padding); `ret 0Ch`.
// Identity: called by the software voice's ring block 0x00C5C360 for a one-channel source; GameCODA 2.10 SDK CODAApi.lib defines the symbol; it was CMixBuffer::MixMono16Ramped (descriptive).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#define FABLE_RETAIL_CSALMIXER_DISCRETE_FRAMES
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"

void CSalMixer::MixFrameMonoFade(const short* pInput, const unsigned short* const gains, const short* const steps)
{
    for (unsigned int i = 0; i < m_nOutputChannels; ++i)
        MixFrameFade(pInput, m_mixBufs[i], gains[i], steps[i]);
}

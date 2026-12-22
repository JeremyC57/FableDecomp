// CSalMixer::MixFrameDiscreteStereoFade(const short* pInput, const unsigned short* const gains, const short* const steps) -- two 16-bit planes to the front and rear pairs, gains changing by a step each sample
// Leaf: ?MixFrameDiscreteStereoFade@CSalMixer@@QAEXPBFQBGQBF@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C58420, 244 bytes, thiscall `ret 0Ch`.
// Identity: called by the software voice's ring block 0x00C5C360 for a two-channel source; GameCODA 2.10 SDK CODAApi.lib defines the symbol; it was CMixBuffer::MixStereo16Ramped (descriptive).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#define FABLE_RETAIL_CSALMIXER_DISCRETE_FRAMES
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"

void CSalMixer::MixFrameDiscreteStereoFade(const short* pInput, const unsigned short* const gains, const short* const steps)
{
    if (m_nOutputChannels == 1) {
        MixFrameFade(pInput, m_mixBufs[0], gains[0] >> 1, steps[0] / 2);
        MixFrameFade(pInput + 128, m_mixBufs[0], gains[1] >> 1, steps[1] / 2);
        return;
    }
    MixFrameFade(pInput, m_mixBufs[0], gains[0], steps[0]);
    MixFrameFade(pInput + 128, m_mixBufs[1], gains[1], steps[1]);
    if (m_nOutputChannels >= 4) {
        MixFrameFade(pInput, m_mixBufs[2], gains[2], steps[2]);
        MixFrameFade(pInput + 128, m_mixBufs[3], gains[3], steps[3]);
    }
}

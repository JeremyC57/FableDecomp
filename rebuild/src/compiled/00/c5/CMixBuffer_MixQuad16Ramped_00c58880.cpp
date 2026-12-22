// CSalMixer::MixFrameDiscreteQuadFade(const short* pInput, const unsigned short* const gains, const short* const steps) -- four 16-bit planes to four, two or one output planes, gains changing by a step each sample
// Leaf: ?MixFrameDiscreteQuadFade@CSalMixer@@QAEXPBFQBGQBF@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C58880, 545 bytes, thiscall `ret 0Ch`.
// Identity: called by the software voice's ring block 0x00C5C360 for a four-channel source; the SDK 2.10 has the mono and stereo forms only; the older fork in the game also has this one, named in the SDK's style.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#define FABLE_RETAIL_CSALMIXER_DISCRETE_FRAMES
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"

void CSalMixer::MixFrameDiscreteQuadFade(const short* pInput, const unsigned short* const gains, const short* const steps)
{
    if (m_nOutputChannels == 1) {
        MixFrameFade(pInput, m_mixBufs[0], gains[0] >> 2, steps[0] / 4);
        MixFrameFade(pInput + 128, m_mixBufs[0], gains[1] >> 2, steps[1] / 4);
        MixFrameFade(pInput + 256, m_mixBufs[0], gains[2] >> 2, steps[2] / 4);
        MixFrameFade(pInput + 384, m_mixBufs[0], gains[3] >> 2, steps[3] / 4);
    } else if (m_nOutputChannels == 2) {
        MixFrameFade(pInput, m_mixBufs[0], gains[0] >> 1, steps[0] / 2);
        MixFrameFade(pInput + 128, m_mixBufs[1], gains[1] >> 1, steps[1] / 2);
        MixFrameFade(pInput + 256, m_mixBufs[0], gains[2] >> 1, steps[2] / 2);
        MixFrameFade(pInput + 384, m_mixBufs[1], gains[3] >> 1, steps[3] / 2);
    } else {
        MixFrameFade(pInput, m_mixBufs[0], gains[0], steps[0]);
        MixFrameFade(pInput + 128, m_mixBufs[1], gains[1], steps[1]);
        MixFrameFade(pInput + 256, m_mixBufs[2], gains[2], steps[2]);
        MixFrameFade(pInput + 384, m_mixBufs[3], gains[3], steps[3]);
    }
}

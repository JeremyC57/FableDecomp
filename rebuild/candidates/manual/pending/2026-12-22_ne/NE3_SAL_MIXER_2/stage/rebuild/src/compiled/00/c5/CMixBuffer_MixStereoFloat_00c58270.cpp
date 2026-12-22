// CSalMixer::MixFrameDiscreteStereo(const float* pInput) -- two float planes to the front pair, and to the rear pair when there is one; mono output gets half of each
// Leaf: ?MixFrameDiscreteStereo@CSalMixer@@QAEXPBM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C58270, length 126 bytes (+ int3 padding); `ret 4`.
// Identity: the float overload next to the landed MixFrameDiscreteQuad 0x00C58630 group; GameCODA 2.10 SDK CODAApi.lib defines the symbol; it was CMixBuffer::MixStereoFloat (descriptive).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#define FABLE_RETAIL_CSALMIXER_DISCRETE_FRAMES
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"

void CSalMixer::MixFrameDiscreteStereo(const float* pInput)
{
    if (m_nOutputChannels == 1) {
        MixFrame(pInput, m_mixBufs[0], 0.5f);
        MixFrame(pInput + 128, m_mixBufs[0], 0.5f);
        return;
    }
    MixFrame(pInput, m_mixBufs[0]);
    MixFrame(pInput + 128, m_mixBufs[1]);
    if (m_nOutputChannels >= 4) {
        MixFrame(pInput, m_mixBufs[2]);
        MixFrame(pInput + 128, m_mixBufs[3]);
    }
}

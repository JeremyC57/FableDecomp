// CSalMixer::MixFrameDiscreteStereo(const int* pInput) -- two int planes to the front pair, and to the rear pair when there is one; mono output gets half of each
// Leaf: ?MixFrameDiscreteStereo@CSalMixer@@QAEXPBH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C582F0, length 126 bytes (+ int3 padding); `ret 4`.
// Identity: the int overload; GameCODA 2.10 SDK CODAApi.lib defines the symbol; it was CMixBuffer::MixStereo32 (descriptive).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#define FABLE_RETAIL_CSALMIXER_DISCRETE_FRAMES
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"

void CSalMixer::MixFrameDiscreteStereo(const int* pInput)
{
    if (m_nOutputChannels == 1) {
        MixFrame(pInput, m_mixBufs[0], 0x4000);
        MixFrame(pInput + 128, m_mixBufs[0], 0x4000);
        return;
    }
    MixFrame(pInput, m_mixBufs[0]);
    MixFrame(pInput + 128, m_mixBufs[1]);
    if (m_nOutputChannels >= 4) {
        MixFrame(pInput, m_mixBufs[2]);
        MixFrame(pInput + 128, m_mixBufs[3]);
    }
}

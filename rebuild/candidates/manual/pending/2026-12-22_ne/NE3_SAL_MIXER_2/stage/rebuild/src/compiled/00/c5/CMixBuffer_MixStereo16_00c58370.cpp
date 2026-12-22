// CSalMixer::MixFrameDiscreteStereo(const short* pInput, const unsigned short* const gains) -- two 16-bit planes to the front pair, and to the rear pair when there is one, each with its Q15 gain
// Leaf: ?MixFrameDiscreteStereo@CSalMixer@@QAEXPBFQBG@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C58370, length 161 bytes (+ int3 padding); `ret 8`.
// Identity: called by the software voice's ring block 0x00C5C360 for a two-channel source; GameCODA 2.10 SDK CODAApi.lib defines the symbol and reads the second plane at +0x100 with gains 0..3 as here (MixFrameStereo there takes interleaved samples); it was CMixBuffer::MixStereo16 (descriptive).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#define FABLE_RETAIL_CSALMIXER_DISCRETE_FRAMES
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"

void CSalMixer::MixFrameDiscreteStereo(const short* pInput, const unsigned short* const gains)
{
    if (m_nOutputChannels == 1) {
        MixFrame(pInput, m_mixBufs[0], gains[0] >> 1);
        MixFrame(pInput + 128, m_mixBufs[0], gains[1] >> 1);
        return;
    }
    MixFrame(pInput, m_mixBufs[0], gains[0]);
    MixFrame(pInput + 128, m_mixBufs[1], gains[1]);
    if (m_nOutputChannels >= 4) {
        MixFrame(pInput, m_mixBufs[2], gains[2]);
        MixFrame(pInput + 128, m_mixBufs[3], gains[3]);
    }
}

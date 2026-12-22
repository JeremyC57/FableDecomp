// CSalMixer::MixFrameDiscreteQuad(const short* pInput, const unsigned short* const gains) -- four 16-bit planes to four, two or one output planes, each with its Q15 gain
// Leaf: ?MixFrameDiscreteQuad@CSalMixer@@QAEXPBFQBG@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C58740, 309 bytes, thiscall `ret 8`.
// Identity: called by the software voice's ring block 0x00C5C360 for a four-channel source; the SDK 2.10 has the mono and stereo forms only; the older fork in the game also has this one, named in the SDK's style (MixFrameDiscreteQuad has the float overload there).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#define FABLE_RETAIL_CSALMIXER_DISCRETE_FRAMES
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"

void CSalMixer::MixFrameDiscreteQuad(const short* pInput, const unsigned short* const gains)
{
    if (m_nOutputChannels == 1) {
        MixFrame(pInput, m_mixBufs[0], gains[0] >> 2);
        MixFrame(pInput + 128, m_mixBufs[0], gains[1] >> 2);
        MixFrame(pInput + 256, m_mixBufs[0], gains[2] >> 2);
        MixFrame(pInput + 384, m_mixBufs[0], gains[3] >> 2);
    }
    else if (m_nOutputChannels == 2) {
        MixFrame(pInput, m_mixBufs[0], gains[0] >> 1);
        MixFrame(pInput + 128, m_mixBufs[1], gains[1] >> 1);
        MixFrame(pInput + 256, m_mixBufs[0], gains[2] >> 1);
        MixFrame(pInput + 384, m_mixBufs[1], gains[3] >> 1);
    }
    else {
        MixFrame(pInput, m_mixBufs[0], gains[0]);
        MixFrame(pInput + 128, m_mixBufs[1], gains[1]);
        MixFrame(pInput + 256, m_mixBufs[2], gains[2]);
        MixFrame(pInput + 384, m_mixBufs[3], gains[3]);
    }
}

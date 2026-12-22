// CSalMixer::MixFrameDiscrete5Point1(const short* pInput, const unsigned short* const gains) -- six 16-bit planes (front pair, centre, low frequency, rear pair) to six, four, two or one output planes
// Leaf: ?MixFrameDiscrete5Point1@CSalMixer@@QAEXPBFQBG@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C58AB0, 555 bytes, thiscall `ret 8`.
// Identity: called by the software voice's ring block 0x00C5C360 for a six-channel source; the SDK 2.10 has the mono and stereo forms only; the older fork in the game also has this one, named in the SDK's style (the SDK headers write C_SPEAKER_5POINT1 / IsSpk5Point1Supported).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#define FABLE_RETAIL_CSALMIXER_DISCRETE_FRAMES
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"

void CSalMixer::MixFrameDiscrete5Point1(const short* pInput, const unsigned short* const gains)
{
    if (m_nOutputChannels == 1) {
        MixFrame(pInput, m_mixBufs[0], gains[0] >> 2);
        MixFrame(pInput + 128, m_mixBufs[0], gains[1] >> 2);
        MixFrame(pInput + 256, m_mixBufs[0], gains[4] >> 1);
        MixFrame(pInput + 512, m_mixBufs[0], gains[2] >> 2);
        MixFrame(pInput + 640, m_mixBufs[0], gains[3] >> 2);
    } else if (m_nOutputChannels == 2) {
        MixFrame(pInput, m_mixBufs[0], gains[0] >> 1);
        MixFrame(pInput + 128, m_mixBufs[1], gains[1] >> 1);
        MixFrame(pInput + 256, m_mixBufs[0], gains[4] >> 2);
        MixFrame(pInput + 256, m_mixBufs[1], gains[4] >> 2);
        MixFrame(pInput + 512, m_mixBufs[0], gains[2] >> 1);
        MixFrame(pInput + 640, m_mixBufs[1], gains[3] >> 1);
    } else if (m_nOutputChannels == 4) {
        MixFrame(pInput, m_mixBufs[0], gains[0]);
        MixFrame(pInput + 128, m_mixBufs[1], gains[1]);
        MixFrame(pInput + 256, m_mixBufs[0], gains[4] >> 1);
        MixFrame(pInput + 256, m_mixBufs[1], gains[4] >> 1);
        MixFrame(pInput + 512, m_mixBufs[2], gains[2]);
        MixFrame(pInput + 640, m_mixBufs[3], gains[3]);
    } else {
        MixFrame(pInput, m_mixBufs[0], gains[0]);
        MixFrame(pInput + 128, m_mixBufs[1], gains[1]);
        MixFrame(pInput + 256, m_mixBufs[4], gains[4]);
        MixFrame(pInput + 384, m_mixBufs[5], gains[5]);
        MixFrame(pInput + 512, m_mixBufs[2], gains[2]);
        MixFrame(pInput + 640, m_mixBufs[3], gains[3]);
    }
}

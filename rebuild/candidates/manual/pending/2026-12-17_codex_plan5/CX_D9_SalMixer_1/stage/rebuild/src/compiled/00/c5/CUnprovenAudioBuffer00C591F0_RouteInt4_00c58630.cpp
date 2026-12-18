// CSalMixer::MixFrameDiscreteQuad -- mix four planar blocks into mono, stereo or four channels.
// Leaf: ?MixFrameDiscreteQuad@CSalMixer@@QAEXPBH@Z
// Layout: GameCODA mixer. The six plane pointers start at +4 and the output count is at +0x20.
#define FABLE_RETAIL_CSALMIXER_DISCRETE_QUAD
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"

void CSalMixer::MixFrameDiscreteQuad(const int* source)
{
    if (m_nOutputChannels == 1) {
        MixFrame(source, m_mixBufs[0], 8192);
        MixFrame(source + 128, m_mixBufs[0], 8192);
        MixFrame(source + 256, m_mixBufs[0], 8192);
        MixFrame(source + 384, m_mixBufs[0], 8192);
    } else if (m_nOutputChannels == 2) {
        MixFrame(source, m_mixBufs[0], 16384);
        MixFrame(source + 128, m_mixBufs[1], 16384);
        MixFrame(source + 256, m_mixBufs[0], 16384);
        MixFrame(source + 384, m_mixBufs[1], 16384);
    } else {
        MixFrame(source, m_mixBufs[0]);
        MixFrame(source + 128, m_mixBufs[1]);
        MixFrame(source + 256, m_mixBufs[2]);
        MixFrame(source + 384, m_mixBufs[3]);
    }
}

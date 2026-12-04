// Leaf: ?GetFrame@CSalMixer@@UAEXPAFI@Z
// The retail virtual at mixer slot 10 takes the output pointer and channel.
// Inferred: unsigned int follows the later SDK channel-index type. Four 32-bit
// spellings are ABI-identical in retail. The later SDK method takes only short*.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"

void CSalMixer::GetFrame(short* pOutput, unsigned int channel)
{
    const int* pChanMix = m_mixBufs[channel];
    for (unsigned int i = 0; i < 128; ++i, pOutput += m_nOutputChannels) {
        *pOutput = ConvertSample32To16(*pChanMix);
        ++pChanMix;
    }
}
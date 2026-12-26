// CSalMixerLimiterMMX::MixFrameClear -- zeroes the 128-sample plane of every output channel; also slot 2 of the SSE2 mixer (0x012B5DE0)
// Leaf: ?MixFrameClear@CSalMixerLimiterMMX@@UAEXXZ
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, class CSalMixerLimiterMMX); the class table 0x012B5D40 holds this function in slot 2.
// Naming (kit C_SALTABS_1): the self was ?Clear@CUnprovenMMXAudioBuffer_00C3F660@@UAEXXZ.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"
#include <string.h>

void CSalMixerLimiterMMX::MixFrameClear()
{
    memset(m_mixBufs[0], 0, m_nOutputChannels << 9);
}

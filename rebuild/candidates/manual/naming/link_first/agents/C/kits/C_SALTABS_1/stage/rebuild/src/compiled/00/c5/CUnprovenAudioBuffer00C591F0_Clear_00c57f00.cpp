// CSalMixer::MixFrameClear -- zeroes the 128-sample plane of every output channel
// Leaf: ?MixFrameClear@CSalMixer@@UAEXXZ
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, class CSalMixer); the class table 0x012B8F38 holds this function in slot 2.
// Naming (kit C_SALTABS_1): the self was ?Clear@CUnprovenAudioBuffer_00C591F0@@UAEXXZ.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"
#include <string.h>

void CSalMixer::MixFrameClear()
{
    memset(m_mixBufs[0], 0, m_nOutputChannels << 9);
}

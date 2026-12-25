// CSalMixer::MixFrameClear() -- clears the output planes. GameCODA SDK 2.10 name, bytes equal or by the class table; class: engine/CSalMixer.h.
// Leaf: ?MixFrameClear@CSalMixer@@UAEXXZ
// Naming (R1, 2026-12-24): the self was ?Clear@CUnprovenAudioBuffer_00C591F0@@UAEXXZ.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C57F00.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"
extern "C" void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)
void CSalMixer::MixFrameClear()
{
    memset(m_mixBufs[0], 0, m_nOutputChannels << 9);
}

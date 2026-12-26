// CSalMixer::CSalMixer() -- one headroom bit, no output channel yet, and the six 128-sample planes in the 16-byte aligned part of the own buffer
// Leaf: ??0CSalMixer@@QAE@XZ
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, class CSalMixer); the constructor stores the class table 0x012B8F38.
// Naming (kit C_SALTABS_1): the self was ??0CMixBuffer@@QAE@XZ.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C591F0, length 77 bytes (+ int3 padding); `ret`, returns `this`.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"

CSalMixer::CSalMixer() : m_headroomBits(1), m_nOutputChannels(0)
{
    int* p = (int*)(((unsigned long)m_buffer + 15) & ~15);
    for (int i = 0; i < 6; ++i)
        m_mixBufs[i] = p + 128 * i;
}

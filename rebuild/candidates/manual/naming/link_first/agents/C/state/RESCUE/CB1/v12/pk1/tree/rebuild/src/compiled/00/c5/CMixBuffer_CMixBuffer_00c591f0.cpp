// CSalMixer::CSalMixer() -- six planes of 128 samples in the aligned buffer. GameCODA SDK 2.10 name, bytes equal or by the class table; class: engine/CSalMixer.h.
// Leaf: ??0CSalMixer@@QAE@XZ
// Naming (R1, 2026-12-24): the self was ??0CMixBuffer@@QAE@XZ.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C591F0, length 77 bytes (+ int3 padding); `ret`, returns `this`.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"
CSalMixer::CSalMixer() : m_headroomBits(1), m_nOutputChannels(0)
{
    int* p = (int*)(((unsigned long)m_buffer + 15) & ~15);
    for (int i = 0; i < 6; ++i)
        m_mixBufs[i] = p + 128 * i;
}

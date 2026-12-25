// CSalMixer::MixFrame(const short*, int*, unsigned short) -- adds 128 short samples with a 16 bit gain. GameCODA SDK 2.10 name, bytes equal or by the class table; class: engine/CSalMixer.h.
// Leaf: ?MixFrame@CSalMixer@@UAEXPBFPAHG@Z
// Naming (R1, 2026-12-24): the self was ?MixAdd16@CMixBuffer@@UAEXPBFPAJG@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C580C0, 116 bytes (+ int3 padding), thiscall `ret 0Ch`; a slot of the CMixBuffer vtable 0x012B8F38 (shared by
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"
void CSalMixer::MixFrame(const short* src, int* dst, unsigned short gain)
{
    for (int i = 0; i < 128; ++i)
        dst[i] += (src[i] * gain) >> 15;
}

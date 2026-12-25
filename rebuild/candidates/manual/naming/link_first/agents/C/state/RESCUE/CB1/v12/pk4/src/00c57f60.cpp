// CSalMixer::MixFrame(const float*, int*, unsigned short) -- the same with a 16 bit gain. GameCODA SDK 2.10 name, bytes equal or by the class table; class: engine/CSalMixer.h.
// Leaf: ?MixFrame@CSalMixer@@UAEXPBMPAHG@Z
// Naming (R1, 2026-12-24): the self was ?MixAddFloatGain16@CMixBuffer@@UAEXPBMPAJG@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C57F60, 88 bytes (+ int3 padding), thiscall `ret 0Ch`; slot 7 of the
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"
#include "libpk/FtoL.h"
void CSalMixer::MixFrame(const float* src, int* dst, unsigned short gain)
{
    float scale = gain * (1.0f / 32768.0f);
    for (int i = 0; i < 128; ++i)
        dst[i] += FtoL(scale * src[i]);
}

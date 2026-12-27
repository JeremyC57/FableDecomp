// CSalMixer::MixFrame(const float*, int*, float) -- the same with a float gain. GameCODA SDK 2.10 name, bytes equal or by the class table; class: engine/CSalMixer.h.
// Leaf: ?MixFrame@CSalMixer@@UAEXPBMPAHM@Z
// Naming (R1, 2026-12-24): the self was ?MixAddFloatGain@CMixBuffer@@UAEXPBMPAJM@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C57FC0, 57 bytes (+ int3 padding), thiscall `ret 0Ch`; slot 6 of the
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"
#include "libpk/FtoL.h"
void CSalMixer::MixFrame(const float* src, int* dst, float gain)
{
    for (int i = 0; i < 128; ++i)
        dst[i] += FtoL(src[i] * gain);
}

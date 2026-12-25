// CSalMixer::MixFrameFade(const short*, int*, unsigned short, short) -- the same with a gain that changes by a step. GameCODA SDK 2.10 name, bytes equal or by the class table; class: engine/CSalMixer.h.
// Leaf: ?MixFrameFade@CSalMixer@@UAEXPBFPAHGF@Z
// Naming (R1, 2026-12-24): the self was ?MixAdd16Ramp@CMixBuffer@@UAEXPBFPAJGF@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C58140, 137 bytes, thiscall `ret 10h` (`this` unused).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"
void CSalMixer::MixFrameFade(const short* src, int* dst, unsigned short gain, short step)
{
    for (int i = 0; i < 128; ++i) {
        dst[i] += (src[i] * gain) >> 15;
        gain += step;
    }
}

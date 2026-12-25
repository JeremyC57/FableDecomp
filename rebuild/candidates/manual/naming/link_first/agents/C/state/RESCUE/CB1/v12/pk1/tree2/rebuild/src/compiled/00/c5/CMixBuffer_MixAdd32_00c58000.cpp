// CSalMixer::MixFrame(const int*, int*) -- adds 128 integer samples to a plane. GameCODA SDK 2.10 name, bytes equal or by the class table; class: engine/CSalMixer.h.
// Leaf: ?MixFrame@CSalMixer@@UAEXPBHPAH@Z
// Naming (R1, 2026-12-24): the self was ?MixAdd32@CMixBuffer@@UAEXPBJPAJ@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C58000, 59 bytes (+ int3 padding), thiscall `ret 8`; a slot of the CMixBuffer vtable 0x012B8F38 (shared by
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"
void CSalMixer::MixFrame(const int* src, int* dst)
{
    for (int i = 0; i < 128; ++i)
        dst[i] += src[i];
}

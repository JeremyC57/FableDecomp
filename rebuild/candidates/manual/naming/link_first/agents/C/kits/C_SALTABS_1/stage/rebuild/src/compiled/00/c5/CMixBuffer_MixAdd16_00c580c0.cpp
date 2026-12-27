// CSalMixer::MixFrame -- adds 128 samples of 16 bits, scaled by a gain of 1.15
// Leaf: ?MixFrame@CSalMixer@@UAEXPBFPAHG@Z
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, class CSalMixer); the class table 0x012B8F38 holds this function in slot 3.
// Naming (kit C_SALTABS_1): the self was ?MixAdd16@CMixBuffer@@UAEXPBFPAJG@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C580C0, 116 bytes (+ int3 padding), thiscall `ret 0Ch`; a slot of the CMixBuffer vtable 0x012B8F38 (shared by
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"

void CSalMixer::MixFrame(const short* pInput, int* pOutput, unsigned short gain)
{
    for (int i = 0; i < 128; ++i)
        pOutput[i] += (pInput[i] * gain) >> 15;
}

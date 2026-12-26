// CSalMixer::MixFrameFade -- adds 128 samples of 16 bits with a gain that moves by a step per sample
// Leaf: ?MixFrameFade@CSalMixer@@UAEXPBFPAHGF@Z
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, class CSalMixer); the class table 0x012B8F38 holds this function in slot 9.
// Naming (kit C_SALTABS_1): the self was ?MixAdd16Ramp@CMixBuffer@@UAEXPBFPAJGF@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C58140, 137 bytes, thiscall `ret 10h` (`this` unused).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"

void CSalMixer::MixFrameFade(const short* pInput, int* pOutput, unsigned short gain, short step)
{
    for (int i = 0; i < 128; ++i) {
        pOutput[i] += (pInput[i] * gain) >> 15;
        gain += step;
    }
}

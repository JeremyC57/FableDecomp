// CSalMixer::MixFrame -- adds 128 samples of 32 bits, scaled by a gain of 1.15
// Leaf: ?MixFrame@CSalMixer@@UAEXPBHPAHG@Z
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, SalMixer.obj: MixFrame of CSalMixer); that library has three overloads, this argument list is read from Fable.exe. Slot 4 of the class table 0x012B8F38.
// Naming (kit C_SALTABS_1): the self was ?MixAdd32Gain@CMixBuffer@@UAEXPBJPAJG@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C58040, 113 bytes (+ int3 padding), thiscall `ret 0Ch`; a slot of the CMixBuffer vtable 0x012B8F38 (shared by
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"

void CSalMixer::MixFrame(const int* pInput, int* pOutput, unsigned short gain)
{
    for (int i = 0; i < 128; ++i)
        pOutput[i] += (pInput[i] * gain) >> 15;
}

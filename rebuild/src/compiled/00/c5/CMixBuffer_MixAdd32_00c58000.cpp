// CSalMixer::MixFrame -- adds 128 samples of 32 bits
// Leaf: ?MixFrame@CSalMixer@@UAEXPBHPAH@Z
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, class CSalMixer); the class table 0x012B8F38 holds this function in slot 5.
// Naming (kit C_SALTABS_1): the self was ?MixAdd32@CMixBuffer@@UAEXPBJPAJ@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C58000, 59 bytes (+ int3 padding), thiscall `ret 8`; a slot of the CMixBuffer vtable 0x012B8F38 (shared by
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"

void CSalMixer::MixFrame(const int* pInput, int* pOutput)
{
    for (int i = 0; i < 128; ++i)
        pOutput[i] += pInput[i];
}

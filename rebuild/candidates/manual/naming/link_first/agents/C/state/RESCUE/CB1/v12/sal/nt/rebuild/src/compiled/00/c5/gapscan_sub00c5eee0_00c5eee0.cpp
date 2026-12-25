// CSalOutputNull::GetMinBufferSamples() -- slot 9: 128 samples
// Leaf: ?GetMinBufferSamples@CSalOutputNull@@UBEIXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5EEE0.
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, SalOutputNull.obj): the class whose table 0x012B9174 holds this function in slot 9.
// Naming (kit C_PKTABLES_4): the self was ?ReturnConstant_00c5eee0@T@@QAEHXZ.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "rebuild_abi.h"
#include "engine/CSalOutputNull.h"

unsigned int CSalOutputNull::GetMinBufferSamples() const
{
    return 128;
}

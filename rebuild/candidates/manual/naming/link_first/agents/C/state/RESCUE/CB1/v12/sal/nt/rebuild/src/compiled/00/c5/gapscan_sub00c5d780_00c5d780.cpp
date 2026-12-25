// CSalOutputMM::GetMinBufferSamples() -- slot 9: 0x1180 samples
// Leaf: ?GetMinBufferSamples@CSalOutputMM@@UBEIXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5D780.
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, SalOutputMM.obj): the class whose table 0x012B8FCC holds this function in slot 9.
// Naming (kit C_PKTABLES_4): the self was ?ReturnConstant_00c5d780@T@@QAEHXZ.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "rebuild_abi.h"
#include "engine/CSalOutputMM.h"

unsigned int CSalOutputMM::GetMinBufferSamples() const
{
    return 0x1180;
}

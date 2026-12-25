// CSalOutputMM::Release() -- slot 2: releases the device and the buffers through slot 5
// Leaf: ?Release@CSalOutputMM@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5D600.
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, SalOutputMM.obj): the class whose table 0x012B8FCC holds this function in slot 2.
// Naming (kit C_PKTABLES_4): the self was ?ForwardToVirtual_00c5d600@T@@QAEXXZ.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "rebuild_abi.h"
#include "engine/CSalOutputMM.h"

void CSalOutputMM::Release()
{
    ReleaseBuffer();
}

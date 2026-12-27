// CSalOutputNull::Create(device, window, multithreaded) -- slot 1: nothing to open
// Leaf: ?Create@CSalOutputNull@@UAE_NPBU_GUID@@PAUHWND__@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5EE10.
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, SalOutputNull.obj): the class whose table 0x012B9174 holds this function in slot 1.
// Naming (kit C_PKTABLES_4): the self was ?Get@T@@QAE_NHHH@Z.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "rebuild_abi.h"
#include "engine/CSalOutputNull.h"

bool CSalOutputNull::Create(const GUID*, HWND, bool)
{
    return true;
}

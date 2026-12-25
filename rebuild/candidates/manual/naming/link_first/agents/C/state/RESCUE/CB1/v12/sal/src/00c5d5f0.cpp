// CSalOutputMM::Create(device, window, multithreaded) -- slot 1: true when Windows has a wave output device
// Leaf: ?Create@CSalOutputMM@@UAE_NPBU_GUID@@PAUHWND__@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5D5F0, 14 bytes (+ int3 padding), thiscall `ret 0Ch`; slot 1 of the
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, SalOutputMM.obj): the class whose table 0x012B8FCC holds this function in slot 1.
// Naming (kit C_SALTABS_1): the self was ?Initialize@CAudioWaveOut@@UAE_NPBXPAX_N@Z.
extern "C" __declspec(dllimport) unsigned int __stdcall waveOutGetNumDevs();   // IAT 0x01440498
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "rebuild_abi.h"
#include "engine/CSalOutputMM.h"

bool CSalOutputMM::Create(const GUID*, HWND, bool)
{
    if (waveOutGetNumDevs() == 0)
        return false;
    return true;
}

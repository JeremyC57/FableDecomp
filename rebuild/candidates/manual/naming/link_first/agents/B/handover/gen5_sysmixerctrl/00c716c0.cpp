// CSalSysMixerCtrl::~CSalSysMixerCtrl() -- GameCODA: Release
// Leaf: ??1CSalSysMixerCtrl@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C716C0, 5 bytes (`jmp Release`, 0x00C715D0), equal to GameCODA SDK 2.10 CODAApi.lib SalSysMixerCtrl.obj.
#include "engine/CSalSysMixerCtrl.h"

CSalSysMixerCtrl::~CSalSysMixerCtrl()
{
    Release();
}

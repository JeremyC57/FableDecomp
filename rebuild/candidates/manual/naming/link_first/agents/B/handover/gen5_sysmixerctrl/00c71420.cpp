// CSalSysMixerCtrl::CSalSysMixerCtrl() -- GameCODA: no mixer open, no saved volume, no control bound
// Leaf: ??0CSalSysMixerCtrl@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C71420, 16 bytes, equal to GameCODA SDK 2.10 CODAApi.lib SalSysMixerCtrl.obj.
// Shape: the third store is the byte at +0x28, the first character of the control's long name (VolumeControl.szName).
#include "engine/CSalSysMixerCtrl.h"

CSalSysMixerCtrl::CSalSysMixerCtrl()
{
    Mixer = 0;
    SavedVolume = 0;
    VolumeControl.szName[0] = 0;
}

// CSalSysMixerCtrl::CSalSysMixerCtrl() -- no mixer open, no volume control bound
// Leaf: ??0CSalSysMixerCtrl@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C71420.
// Name: GameCODA SDK 2.10 CODAApi.lib SalSysMixerCtrl.obj ??0CSalSysMixerCtrl@@QAE@XZ (16 bytes).
// Naming (GEN5, 2026-12-22, kit GEN_SDK_5): the self was ??0CUnprovenMixerVolumeControl_00c71420@@QAE@XZ.
#include "engine/CSalSysMixerCtrl.h"

CSalSysMixerCtrl::CSalSysMixerCtrl()
{
    m_hMixer = 0;
    m_dwWaveVolume = 0;
    m_WaveOutMxc.szName[0] = 0;
}

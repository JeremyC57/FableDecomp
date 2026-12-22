// CSalSysMixerCtrl::Release() -- when a mixer is open: put the volume back if a control was bound, close the mixer
// Leaf: ?Release@CSalSysMixerCtrl@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C715D0.
// Name: GameCODA SDK 2.10 CODAApi.lib SalSysMixerCtrl.obj ?Release@CSalSysMixerCtrl@@QAEXXZ (105 bytes, the same callees).
// Naming (GEN5, 2026-12-22, kit GEN_SDK_5): the self was ?CloseAndCleanup@CAudioMixer@@QAEXXZ.
#include "engine/CSalSysMixerCtrl.h"
extern "C" __declspec(dllimport) unsigned int __stdcall mixerSetControlDetails(void* mixer, MIXERCONTROLDETAILS* details, unsigned long flags);   // IAT 0x014404C8
extern "C" __declspec(dllimport) unsigned int __stdcall mixerClose(HMIXER mixer);   // IAT 0x014404C4

void CSalSysMixerCtrl::Release()
{
    if (m_hMixer) {
        if (m_WaveOutMxc.szName[0]) {
            MIXERCONTROLDETAILS details;
            details.cbStruct = sizeof(details);
            details.dwControlID = m_WaveOutMxc.dwControlID;
            details.cChannels = 1;
            details.cMultipleItems = 0;
            details.cbDetails = sizeof(m_dwWaveVolume);
            details.paDetails = &m_dwWaveVolume;
            mixerSetControlDetails(m_hMixer, &details, MIXER_OBJECTF_HMIXER);
        }
        mixerClose(m_hMixer);
        m_hMixer = 0;
    }
}

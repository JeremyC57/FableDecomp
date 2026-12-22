// CSalSysMixerCtrl::SetWaveOutVolume(float volume) -- set the volume control to that fraction of its range
// Leaf: ?SetWaveOutVolume@CSalSysMixerCtrl@@QAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C71640.
// Name: GameCODA SDK 2.10 CODAApi.lib SalSysMixerCtrl.obj ?SetWaveOutVolume@CSalSysMixerCtrl@@QAEXM@Z (122 bytes, the same callees).
// Naming (GEN5, 2026-12-22, kit GEN_SDK_5): the self was ?SetVolume@CAudioMixer@@QAEXM@Z.
#include "engine/CSalSysMixerCtrl.h"
extern "C" __declspec(dllimport) unsigned int __stdcall mixerSetControlDetails(void* mixer, MIXERCONTROLDETAILS* details, unsigned long flags);   // IAT 0x014404C8

void CSalSysMixerCtrl::SetWaveOutVolume(float volume)
{
    unsigned long minimum = m_WaveOutMxc.Bounds.dwMinimum;
    unsigned long value = minimum + (unsigned long)((float)(m_WaveOutMxc.Bounds.dwMaximum - minimum) * volume);
    MIXERCONTROLDETAILS details;
    details.cbStruct = sizeof(details);
    details.dwControlID = m_WaveOutMxc.dwControlID;
    details.cChannels = 1;
    details.cMultipleItems = 0;
    details.cbDetails = sizeof(value);
    details.paDetails = &value;
    mixerSetControlDetails(m_hMixer, &details, MIXER_OBJECTF_HMIXER);
}

// CSalSysMixerCtrl::Create(const char* deviceName) -- open the mixer of the named device, bind the volume control of its wave-out line and keep the present volume
// Leaf: ?Create@CSalSysMixerCtrl@@QAE_NPBD@Z
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C71430.
// Name: GameCODA SDK 2.10 CODAApi.lib SalSysMixerCtrl.obj ?Create@CSalSysMixerCtrl@@QAE_NPBD@Z (the same callees; retail is built with /GS).
// Naming (GEN5, 2026-12-22, kit GEN_SDK_5): the self was ?EnumerateAndOpenDevice@CAudioMixer@@QAE_NPBD@Z.
#include "engine/CSalSysMixerCtrl.h"
#include <string.h>

typedef unsigned long DWORD_;
struct MIXERCAPSA_ {                             // 0x30
    unsigned short wMid, wPid;
    DWORD_ vDriverVersion;
    char szPname[32];
    DWORD_ fdwSupport;
    DWORD_ cDestinations;
};
struct MIXERLINEA_ {                             // 0xa8
    DWORD_ cbStruct, dwDestination, dwSource, dwLineID, fdwLine, dwUser, dwComponentType, cChannels, cConnections,
           cControls;
    char szShortName[16];
    char szName[64];
    struct { DWORD_ dwType, dwDeviceID; unsigned short wMid, wPid; DWORD_ vDriverVersion; char szPname[32]; } Target;
};
struct MIXERLINECONTROLSA_ {                     // 0x18
    DWORD_ cbStruct, dwLineID, dwControlType, cControls, cbmxctrl;
    MIXERCONTROLA* pamxctrl;
};
extern "C" {
__declspec(dllimport) unsigned int __stdcall mixerGetNumDevs();
__declspec(dllimport) unsigned int __stdcall mixerGetDevCapsA(unsigned int id, MIXERCAPSA_* caps, unsigned int size);
__declspec(dllimport) unsigned int __stdcall mixerOpen(HMIXER* mixer, unsigned int id, DWORD_ callback, DWORD_ instance, DWORD_ flags);
__declspec(dllimport) unsigned int __stdcall mixerGetLineInfoA(void* mixer, MIXERLINEA_* line, DWORD_ flags);
__declspec(dllimport) unsigned int __stdcall mixerGetLineControlsA(void* mixer, MIXERLINECONTROLSA_* controls, DWORD_ flags);
__declspec(dllimport) unsigned int __stdcall mixerGetControlDetailsA(void* mixer, MIXERCONTROLDETAILS* details, DWORD_ flags);
}

bool CSalSysMixerCtrl::Create(const char* deviceName)
{
    MIXERCAPSA_ caps;
    caps.szPname[0] = 0;
    unsigned int count = mixerGetNumDevs();
    unsigned int id;
    for (id = 0; id < count; ++id) {
        if (mixerGetDevCapsA(id, &caps, sizeof(caps)) != 0)
            return false;
        if (strcmp(caps.szPname, deviceName) == 0)
            break;
    }
    if (id == count)
        return false;
    if (mixerOpen(&m_hMixer, id, 0, 0, 0) != 0)
        return false;
    MIXERLINEA_ line;
    line.cbStruct = sizeof(line);
    line.dwComponentType = 0x1008;               // MIXERLINE_COMPONENTTYPE_SRC_WAVEOUT
    if (mixerGetLineInfoA(m_hMixer, &line, 0x80000003) != 0)
        return false;
    MIXERLINECONTROLSA_ controls;
    controls.cbStruct = sizeof(controls);
    controls.dwLineID = line.dwLineID;
    controls.dwControlType = 0x50030001;         // MIXERCONTROL_CONTROLTYPE_VOLUME
    controls.cControls = 1;
    controls.cbmxctrl = sizeof(MIXERCONTROLA);
    controls.pamxctrl = &m_WaveOutMxc;
    if (mixerGetLineControlsA(m_hMixer, &controls, 0x80000002) == 0) {
        MIXERCONTROLDETAILS details;
        details.cbStruct = sizeof(details);
        details.dwControlID = m_WaveOutMxc.dwControlID;
        details.cChannels = 1;
        details.cMultipleItems = 0;
        details.cbDetails = sizeof(DWORD_);
        details.paDetails = &m_dwWaveVolume;
        bool ok = mixerGetControlDetailsA(m_hMixer, &details, 0x80000000) == 0;
        return ok;
    }
    return false;
}

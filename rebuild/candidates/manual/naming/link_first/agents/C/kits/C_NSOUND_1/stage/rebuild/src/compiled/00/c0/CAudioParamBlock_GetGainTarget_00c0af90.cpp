// CAudioParamBlock::GetGainSendFader(unsigned int fader) -- under the audio lock: the target of the ramped gain, wrapped into [-pi, pi) when the parameter is an angle; 0.0 for a fader of 16 or more
// Leaf: ?GetGainSendFader@CAudioParamBlock@@UAEMI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C0AF90. Slot 1 of the class table 0x012B1E84.
// Name: slot 1 of LHA::CMixer in the type records of FableWin.pdb and Ego_r.pdb; the class CAudioParamBlock is descriptive.
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ?GetGainTarget@CAudioParamBlock@@UAEMK@Z.
#define FABLE_RETAIL_AUDIOPARAMBLOCK_TABLE
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CAudioParamBlock.h"
extern PKCCriticalSection g_soundSystemLock;                  // 0x0143BB14

float CAudioParamBlock::GetGainSendFader(unsigned int fader)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    if (fader >= 16)
        return 0.0f;
    CRampedParam& gain = m_gains[fader];
    const float value = gain.m_target;
    return gain.m_bAngle ?
        (value >= 3.1415927410125732f ? value - 6.2831854820251465f :
         (value < -3.1415927410125732f ? value + 6.2831854820251465f : value)) : value;
}

// CAudioParamBlock::GetInstantaneousGainSendFader(unsigned int fader) -- under the audio lock: the current value of the ramped gain, wrapped like the target; 0.0 for a fader of 16 or more
// Leaf: ?GetInstantaneousGainSendFader@CAudioParamBlock@@UAEMI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C0B060. Slot 2 of the class table 0x012B1E84.
// Name: slot 2 of LHA::CMixer in the type records of FableWin.pdb and Ego_r.pdb; the class CAudioParamBlock is descriptive.
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ?GetGainValue@CAudioParamBlock@@UAEMK@Z.
#define FABLE_RETAIL_AUDIOPARAMBLOCK_TABLE
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CAudioParamBlock.h"
extern PKCCriticalSection g_soundSystemLock;                  // 0x0143BB14

float CAudioParamBlock::GetInstantaneousGainSendFader(unsigned int fader)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    if (fader >= 16)
        return 0.0f;
    CRampedParam& gain = m_gains[fader];
    const float value = gain.m_value;
    return gain.m_bAngle ?
        (value >= 3.1415927410125732f ? value - 6.2831854820251465f :
         (value < -3.1415927410125732f ? value + 6.2831854820251465f : value)) : value;
}

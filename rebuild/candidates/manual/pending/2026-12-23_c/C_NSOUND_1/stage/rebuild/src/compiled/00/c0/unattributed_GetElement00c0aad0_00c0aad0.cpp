// CAudioParamBlock::GetPitchSendFader(unsigned int fader) -- under the audio lock: the pitch factor, 0.0 for a fader of 8 or more
// Leaf: ?GetPitchSendFader@CAudioParamBlock@@UAEMI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C0AAD0, 129 bytes. Slot 6 of the class table 0x012B1E84.
// Name: slot 6 of LHA::CMixer in the type records of FableWin.pdb and Ego_r.pdb; the class CAudioParamBlock is descriptive.
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ?GetElement@CCombatAbilityDef_00c0aad0@@QAEMK@Z.
#define FABLE_RETAIL_AUDIOPARAMBLOCK_TABLE
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CAudioParamBlock.h"
extern PKCCriticalSection g_soundSystemLock;                  // 0x0143BB14

float CAudioParamBlock::GetPitchSendFader(unsigned int fader)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    if (fader >= 8)
        return 0.0f;
    return m_pitchFactors[fader];
}

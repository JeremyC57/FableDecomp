// CAudioParamBlock::SetGainSendFaderName(unsigned int fader, const char* name) -- under the audio lock: the name of a gain fader (the constructor calls them G0 .. G15)
// Leaf: ?SetGainSendFaderName@CAudioParamBlock@@UAEXIPBD@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C0AA40, 141 bytes. Slot 4 of the class table 0x012B1E84.
// Name: slot 4 of LHA::CMixer in the type records of FableWin.pdb and Ego_r.pdb; the class CAudioParamBlock is descriptive.
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ?SetName@CNameTable_00c0aa40@@QAEXKPBD@Z.
#define FABLE_RETAIL_AUDIOPARAMBLOCK_TABLE
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ASSIGN_SETAT
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CAudioParamBlock.h"
extern PKCCriticalSection g_soundSystemLock;                  // 0x0143BB14

void CAudioParamBlock::SetGainSendFaderName(unsigned int fader, const char* name)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    if (fader < 16)
        m_gainNames[fader] = CString(name);
}

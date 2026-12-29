// CAudioParamBlock::GetPitchSendFaderCount() -- under the audio lock: the number of pitch faders, 8
// Leaf: ?GetPitchSendFaderCount@CAudioParamBlock@@UAEIXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C0AC00, 34 bytes. Slot 7 of the class table 0x012B1E84.
// Name: slot 7 of LHA::CMixer in the type records of FableWin.pdb and Ego_r.pdb; the class CAudioParamBlock is descriptive.
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ?GetSecondTableCount@CAudioObject_00c0ac00@@QAEJXZ.
#define FABLE_RETAIL_AUDIOPARAMBLOCK_TABLE
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CAudioParamBlock.h"
extern PKCCriticalSection g_soundSystemLock;                  // 0x0143BB14

unsigned int CAudioParamBlock::GetPitchSendFaderCount()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    return 8;
}

// CStreamSoundBank::GetAudioDriverCount(): the number of drivers in the bank.
// Leaf: ?GetAudioDriverCount@CStreamSoundBank@@UAEIXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0E980, 95 bytes.
// Identity: slot 1 of table 0x012B25A8, which implements LHA::CBank (class records of Ego_r.pdb and FableWin.pdb): the name is the interface's.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ?Query@CHTE_Executioner_00c0e980@@QAEJXZ.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"
#include "libpk/PKCProtectionInstance.h"

extern PKCCriticalSection g_soundSystemLock;                              // 0x0143BB14

unsigned int CStreamSoundBank::GetAudioDriverCount()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    return m_drivers.GetCount();
}

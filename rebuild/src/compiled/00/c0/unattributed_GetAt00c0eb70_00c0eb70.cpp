// CStreamSoundBank::GetAudioDriver(unsigned int index): the driver with this index, 0 when there are fewer.
// Leaf: ?GetAudioDriver@CStreamSoundBank@@UAEPAVCDriver@LHA@@I@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0EB70, 150 bytes.
// Identity: slot 2 of table 0x012B25A8, which implements LHA::CBank (class records of Ego_r.pdb and FableWin.pdb): the name is the interface's.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ?GetAt@CCollection_00c0eb70@@QAEPAXK@Z.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"
#include "libpk/PKCProtectionInstance.h"

extern PKCCriticalSection g_soundSystemLock;                              // 0x0143BB14

LHA::CDriver* CStreamSoundBank::GetAudioDriver(unsigned int index)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    if (index >= (unsigned int)m_drivers.GetCount())
        return 0;
    return GetDriver(index);
}

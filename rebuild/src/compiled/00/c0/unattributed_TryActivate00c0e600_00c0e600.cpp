// CStreamSoundBank::SetBinaryLocation(const unsigned short* path): opens another file for the bank; a deferred bank keeps its own.
// Leaf: ?SetBinaryLocation@CStreamSoundBank@@UAE_NPBG@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0E600, 171 bytes.
// Identity: slot 5 of table 0x012B25A8, which implements LHA::CBank (class records of Ego_r.pdb and FableWin.pdb): the name is the interface's.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the function was TryActivate, and its mangled name held the bank's older descriptive class name.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CAudioFile.h"
#include "libpk/CSoundSystemOwner.h"
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23           // the class of the file manager
#include "libpk/PKCFileManager.h"

extern PKCCriticalSection g_soundSystemLock;                              // 0x0143BB14
bool CStreamSoundBank::SetBinaryLocation(const unsigned short* path)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    if (m_bDeferred)
        return false;
    if (m_pStream) {
        reinterpret_cast<CAudioFile*>(m_pStream)->Close();
        m_pStream = 0;
    }
    m_pStream = reinterpret_cast<CStreamBlockReader*>(m_pSystem->Loader->Open(path));
    if (!m_pStream)
        return false;
    return true;
}

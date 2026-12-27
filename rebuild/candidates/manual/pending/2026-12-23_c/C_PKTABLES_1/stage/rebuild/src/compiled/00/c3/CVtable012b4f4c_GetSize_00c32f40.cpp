// CDefaultAudioFile::GetSize(unsigned long*) -- slot 0 of the class table 0x012B4F4C: asks the manager with the file's key.
// Leaf: ?GetSize@CDefaultAudioFile@@UAE_NPAK@Z
// Naming (R1, 2026-12-24): the self was ?GetSize@CVtable_012b4f4c@@UAE_NPAK@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C32F40, 20 bytes, thiscall, `ret 4`, bool result.
#include "libpk/CDefaultAudioFile.h"
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_FILE_METHODS
#include "libpk/PKCDefaultFileManager.h"
bool CDefaultAudioFile::GetSize(unsigned long* size)
{
    return m_pManager->GetFileSize(m_key, size);
}

// CDefaultAudioFile::Read(...) -- slot 1 of the class table 0x012B4F4C: the count in units of GetUnitSize() becomes a size in bytes.
// Leaf: ?Read@CDefaultAudioFile@@UAE_NKJPAX000@Z
// Naming (R1, 2026-12-24): the self was ?Read@CVtable_012b4f4c@@UAE_NKJPAX000@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C32F60, 52 bytes, thiscall, `ret 18h`.
#include "libpk/CDefaultAudioFile.h"
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_FILE_METHODS
#include "libpk/PKCDefaultFileManager.h"
bool CDefaultAudioFile::Read(unsigned long count, long unused, void* a, void* b, void* c, void* d)
{
    return m_pManager->QueueRead(m_key, GetUnitSize() * count, a, b, c, d);
}

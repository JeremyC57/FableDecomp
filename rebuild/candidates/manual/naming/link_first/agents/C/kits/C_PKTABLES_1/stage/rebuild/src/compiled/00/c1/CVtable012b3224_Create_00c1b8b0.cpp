// CForwardingFileManager::Open: opens the file with the other manager and wraps it (table 0x012B3224, slot 0). Built under /EHsc. Descriptive.
// Leaf: ?Open@CForwardingFileManager@@UAEPAVCAudioFile@@PBG@Z
// Flags: /O2 /Oy /W3 /EHsc
// Naming (R1, 2026-12-24): the self was ?Create@CVtable_012b3224@@UAEPAUCVtable_012b4f60@@J@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1B8B0, 118 bytes, thiscall, `ret 4`. Built under /EHsc (the EH frame
void* __cdecl operator new(unsigned int size);       // 0x00BFEA1A
#include "libpk/CForwardingAudioFile.h"

CAudioFile* CForwardingFileManager::Open(const unsigned short* name)
{
    CAudioFile* file = m_pFiles->Open(name);
    if (!file)
        return 0;
    return new CForwardingAudioFile(this, file);
}

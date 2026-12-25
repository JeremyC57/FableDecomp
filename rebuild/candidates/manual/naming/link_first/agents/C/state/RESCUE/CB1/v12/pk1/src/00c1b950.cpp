// CForwardingFileManager::CForwardingFileManager (table 0x012B3224). Descriptive.
// Leaf: ??0CForwardingFileManager@@QAE@PAVPKCFileManager@@@Z
// Naming (R1, 2026-12-24): the self was ??0CVtable_012b3224@@QAE@PAX@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1B950, oracle length 18 bytes.
#define FABLE_RETAIL_PKCFILEMANAGER_INLINE_DTOR
#include "libpk/CForwardingAudioFile.h"

CForwardingFileManager::CForwardingFileManager(PKCFileManager* files)
    : m_pFiles(files)
{
}

// CDefaultAudioFile::CDefaultAudioFile: keeps the manager and the key of the open file; table 0x012B4F4C. Descriptive.
// Leaf: ??0CDefaultAudioFile@@QAE@PAVPKCDefaultFileManager@@K@Z
// Naming (R1, 2026-12-24): the self was ??0CVtable_012b4f4c@@QAE@PAX0@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C32FC0, length 25 bytes.
#define FABLE_RETAIL_CAUDIOFILE_INLINE_DTOR
#include "libpk/CDefaultAudioFile.h"

CDefaultAudioFile::CDefaultAudioFile(PKCDefaultFileManager* manager, unsigned long key)
    : m_pManager(manager), m_key(key)
{
}

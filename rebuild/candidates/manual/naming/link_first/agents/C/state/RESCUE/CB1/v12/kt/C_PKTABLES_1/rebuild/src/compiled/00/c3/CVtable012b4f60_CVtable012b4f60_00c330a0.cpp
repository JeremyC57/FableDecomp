// CForwardingAudioFile::CForwardingAudioFile (table 0x012B4F60). Descriptive.
// Leaf: ??0CForwardingAudioFile@@QAE@PAVCForwardingFileManager@@PAVCAudioFile@@@Z
// Naming (R1, 2026-12-24): the self was ??0CVtable_012b4f60@@QAE@PAX0@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C330A0, length 25 bytes.
#define FABLE_RETAIL_CAUDIOFILE_INLINE_DTOR
#include "libpk/CForwardingAudioFile.h"

CForwardingAudioFile::CForwardingAudioFile(CForwardingFileManager* owner, CAudioFile* file)
    : m_pFile(file), m_pOwner(owner)
{
}

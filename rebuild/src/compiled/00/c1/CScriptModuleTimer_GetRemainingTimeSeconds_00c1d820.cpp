// CStreamedSample::GetFirstBlock(): the number of the block in which the sample starts.
// Leaf: ?GetFirstBlock@CStreamedSample@@QAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1D820, 33 bytes.
// Identity: called by the slots 1 and 2 of table 0x012B32A0 (0x00C1D8C0, 0x00C1D950) as the first argument of the read; descriptive.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ?GetRemainingTimeSeconds@CScriptModuleTimer@@QAEKXZ.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"

unsigned long CStreamedSample::GetFirstBlock()
{
    unsigned long position = GetAlignedPosition();
    return position / m_pHost->m_pStream->GetBlockSize();
}

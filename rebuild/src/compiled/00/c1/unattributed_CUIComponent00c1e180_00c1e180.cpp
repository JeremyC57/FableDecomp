// CBufferedSample::~CBufferedSample(): leaves the buffered samples of the bank.
// Leaf: ??1CBufferedSample@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1E180, 86 bytes.
// Identity: destructor of the class of table 0x012B33C0; the deleting destructor 0x00C1E230 calls it.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ??1CUIComponent_00c1e180@@QAE@XZ.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"

CBufferedSample::~CBufferedSample()
{
    m_pHost->m_bufferedSamples.Remove(this);
}

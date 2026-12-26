// CBufferedSample::CBufferedSample(bank, position, headerSize, compressed, format): adds itself to the buffered samples of the bank.
// Leaf: ??0CBufferedSample@@QAE@PAVCStreamSoundBank@@KJJABUCAudioFormat@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1E110, 110 bytes.
// Identity: constructor that stores table 0x012B33C0; called by CStreamSoundBank::CreateBufferedSample 0x00C0E7E0.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ??0CUIComponent_00c1e110@@QAE@PAUCUIOwner_00c1e110@@PAX111@Z.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"

CBufferedSample::CBufferedSample(CStreamSoundBank* bank, unsigned long position, long headerSize, long compressed, const CAudioFormat& format)
    : CSample(bank, format), m_compressed(compressed), m_headerSize(headerSize), m_position(position)
{
    bank->m_bufferedSamples.Add(this);
}

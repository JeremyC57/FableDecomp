// CStreamedSample::CStreamedSample(bank, position, format).
// Leaf: ??0CStreamedSample@@QAE@PAVCStreamSoundBank@@KABUCAudioFormat@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1D880, 39 bytes.
// Identity: constructor that stores table 0x012B32A0; called by CStreamSoundBank::CreateSample 0x00C0E700.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ??0CDisplayElement_00c1d880@@QAE@JJJ@Z.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"

CStreamedSample::CStreamedSample(CStreamSoundBank* bank, unsigned long position, const CAudioFormat& format) : CSample(bank, format), m_position(position)
{
}

// CStreamSoundBank::CreateSample(format, dataOffset): a new streamed sample, 0x24 bytes.
// Leaf: ?CreateSample@CStreamSoundBank@@QAEPAUCSample@@PBUCAudioFormat@@K@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0E700, 107 bytes.
// Identity: member of the sound bank (table 0x012B25A8); libpk has no PDB or RTTI, the name is descriptive. Called by CBankProcessor::AddSample 0x00C2E190.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the function was CreateSample, and its mangled name held the bank's older descriptive class name.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"

CSample* CStreamSoundBank::CreateSample(const CAudioFormat* format, unsigned long dataOffset)
{
    return new CStreamedSample(this, dataOffset, *format);
}

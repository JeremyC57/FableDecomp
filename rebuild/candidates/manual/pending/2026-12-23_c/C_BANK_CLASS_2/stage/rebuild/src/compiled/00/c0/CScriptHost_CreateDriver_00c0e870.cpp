// CStreamSoundBank::CreateDriver(sample, parameters): a new driver that plays a sample of the bank, 0x1C bytes.
// Leaf: ?CreateDriver@CStreamSoundBank@@QAEPAUCDriver@@PAUCSample@@ABUCSoundPlayParameters@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0E870, 100 bytes.
// Identity: member of the sound bank (table 0x012B25A8); libpk has no PDB or RTTI, the name is descriptive. Called by CBankProcessor::AddDriver 0x00C2E2B0, PKCCustomDrivers::Add16BitDriver 0x00C16310 and CStreamLoadHandler::Process 0x00C267E0.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the function was CreateDriver, and its mangled name held the bank's older descriptive class name.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"

CDriver* CStreamSoundBank::CreateDriver(CSample* sample, const CSoundPlayParameters& params)
{
    return new CDriver(sample, params);
}

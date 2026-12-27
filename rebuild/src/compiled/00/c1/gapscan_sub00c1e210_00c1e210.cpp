// CBufferedSample::CopyData(void* buffer): -1, there is nothing to read.
// Leaf: ?CopyData@CBufferedSample@@UAEJPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1E210, 6 bytes.
// Identity: slot 2 of table 0x012B33C0, the sample that an event has asked for and the bank keeps in memory; the name is that of the slot in CSample (table 0x012B3404), descriptive: libpk has no PDB or RTTI.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ?ReturnConstant_00c1e210@T@@QAEHH@Z.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"

long CBufferedSample::CopyData(void* buffer)
{
    return -1;
}

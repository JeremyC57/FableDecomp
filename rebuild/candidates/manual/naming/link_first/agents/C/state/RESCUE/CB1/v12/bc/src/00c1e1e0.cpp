// CBufferedSample::IsStreamed(): 0.
// Leaf: ?IsStreamed@CBufferedSample@@UAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1E1E0, 3 bytes.
// Identity: slot 3 of table 0x012B33C0, the sample that an event has asked for and the bank keeps in memory; the name is that of the slot in CSample (table 0x012B3404), descriptive: libpk has no PDB or RTTI.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ?ReturnZero_00c1e1e0@T@@QAEHXZ.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"

long CBufferedSample::IsStreamed()
{
    return 0;
}

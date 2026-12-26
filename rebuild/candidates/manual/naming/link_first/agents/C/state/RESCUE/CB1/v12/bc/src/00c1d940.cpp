// CStreamedSample::IsCompressed(): 1.
// Leaf: ?IsCompressed@CStreamedSample@@UAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1D940, 6 bytes.
// Identity: slot 4 of table 0x012B32A0, the sample that stays in the bank file and is read block by block; the name is that of the slot in CSample (table 0x012B3404), descriptive: libpk has no PDB or RTTI.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ?GetIntMember_00c1d940@T@@QAEHXZ.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"

long CStreamedSample::IsCompressed()
{
    return 1;
}

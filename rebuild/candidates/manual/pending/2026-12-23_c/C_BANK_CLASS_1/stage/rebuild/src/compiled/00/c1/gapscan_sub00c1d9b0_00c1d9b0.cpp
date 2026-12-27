// CStreamedSample::GetStreamPosition(): where the sample starts in the bank file.
// Leaf: ?GetStreamPosition@CStreamedSample@@UAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1D9B0, 4 bytes.
// Identity: slot 6 of table 0x012B32A0, the sample that stays in the bank file and is read block by block; the name is that of the slot in CSample (table 0x012B3404), descriptive: libpk has no PDB or RTTI.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ?GetIntMember_00c1d9b0@T@@QAEHXZ.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"

long CStreamedSample::GetStreamPosition()
{
    return m_position;
}

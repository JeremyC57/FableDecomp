// CBufferedSample::GetStreamPosition(): where the sample starts in the bank file.
// Leaf: ?GetStreamPosition@CBufferedSample@@UAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1E220, 4 bytes.
// Identity: slot 6 of table 0x012B33C0, the sample that an event has asked for and the bank keeps in memory; the name is that of the slot in CSample (table 0x012B3404), descriptive: libpk has no PDB or RTTI.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ?GetIntMember_00c1e220@T@@QAEHXZ.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"

long CBufferedSample::GetStreamPosition()
{
    return m_position;
}

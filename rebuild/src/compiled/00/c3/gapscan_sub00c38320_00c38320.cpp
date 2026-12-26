// CSoundEmitter::GetIndexSlot() const -- the number of the emitter
// Leaf: ?GetIndexSlot@CSoundEmitter@@UBEABKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38320, 4 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 0 of the table 0x012B5370. Class: libpk/CSoundEmitter.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ?GetMemberAddress_00c38320@T@@QAEPAUSub@@XZ.
#include "libpk/CSoundEmitter.h"

const unsigned long& CSoundEmitter::GetIndexSlot() const
{
    return m_id;
}

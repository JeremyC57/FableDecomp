// CSoundEmitter::GetPositionFlag(CSoundEventManager* manager) -- whether the position is relative to the listener
// Leaf: ?GetPositionFlag@CSoundEmitter@@UAE_NPAUCSoundEventManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37980, 6 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 8 of the table 0x012B5370. Class: libpk/CSoundEmitter.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ?Get@T@@QAEDH@Z.
#include "libpk/CSoundEmitter.h"

bool CSoundEmitter::GetPositionFlag(CSoundEventManager* manager)
{
    return m_position.Relative;
}

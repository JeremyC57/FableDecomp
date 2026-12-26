// CSoundEmitter::Set3DPosition(CSoundEventManager* manager, const CSoundPosition& position) -- keeps the position and marks it as changed
// Leaf: ?Set3DPosition@CSoundEmitter@@UAEXPAUCSoundEventManager@@ABUCSoundPosition@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37A40, 38 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 5 of the table 0x012B5370. Class: libpk/CSoundEmitter.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ?SetPosition@CSoundEmitter@@UAEXJABUSEmitterPosition@@@Z.
#include "libpk/CSoundEmitter.h"

void CSoundEmitter::Set3DPosition(CSoundEventManager* manager, const CSoundPosition& position)
{
    m_position = position;
    m_positionDirty = true;
}

// CSoundEmitter::GetPosition(CSoundEventManager* manager, long* remaining) -- half of the way, and no known remainder
// Leaf: ?GetPosition@CSoundEmitter@@UAEMPAUCSoundEventManager@@PAJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37A90, 19 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 9 of the table 0x012B5370. Class: libpk/CSoundEmitter.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ?GetDefaultResponse@CSoundEmitter@@UAEMPAXPAH@Z.
#include "libpk/CSoundEmitter.h"

float CSoundEmitter::GetPosition(CSoundEventManager* manager, long* remaining)
{
    *remaining = -1;
    return 0.5f;
}

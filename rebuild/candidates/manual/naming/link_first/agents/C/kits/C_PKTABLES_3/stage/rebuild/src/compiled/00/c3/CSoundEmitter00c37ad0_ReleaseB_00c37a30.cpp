// CSoundEmitter::EventRelease(CSoundEventManager* manager) -- the registry destroys the emitter, as EventStop 0x00C37A00
// Leaf: ?EventRelease@CSoundEmitter@@UAEXPAUCSoundEventManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37A30, 8 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 4 of the table 0x012B5370. Class: libpk/CSoundEmitter.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ?ReleaseB@CSoundEmitter@@UAEXJ@Z.
#include "libpk/CSoundEmitter.h"
#include "libpk/CResourceRegistry.h"

void CSoundEmitter::EventRelease(CSoundEventManager* manager)
{
    m_pOwner->DestroyInstance(this);
}

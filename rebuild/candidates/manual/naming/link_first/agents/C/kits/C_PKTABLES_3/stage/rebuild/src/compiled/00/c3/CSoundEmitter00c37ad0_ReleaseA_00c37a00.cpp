// CSoundEmitter::EventStop(CSoundEventManager* manager) -- the registry destroys the emitter; the manager is not used
// Leaf: ?EventStop@CSoundEmitter@@UAEXPAUCSoundEventManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37A00, 8 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 1 of the table 0x012B5370. Class: libpk/CSoundEmitter.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ?ReleaseA@CSoundEmitter@@UAEXJ@Z.
#include "libpk/CSoundEmitter.h"
#include "libpk/CResourceRegistry.h"

void CSoundEmitter::EventStop(CSoundEventManager* manager)
{
    m_pOwner->DestroyInstance(this);
}

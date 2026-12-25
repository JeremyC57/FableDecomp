// CSoundEmitter::SetUserGain(CSoundEventManager* manager, float gain) -- keeps the gain; SyncVoice3D 0x00C37AD0 hands it on
// Leaf: ?SetUserGain@CSoundEmitter@@UAEXPAUCSoundEventManager@@M@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37A10, 10 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 2 of the table 0x012B5370. Class: libpk/CSoundEmitter.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ?SetScalar@CSoundEmitter@@UAEXJM@Z.
#include "libpk/CSoundEmitter.h"

void CSoundEmitter::SetUserGain(CSoundEventManager* manager, float gain)
{
    m_gain = gain;
}

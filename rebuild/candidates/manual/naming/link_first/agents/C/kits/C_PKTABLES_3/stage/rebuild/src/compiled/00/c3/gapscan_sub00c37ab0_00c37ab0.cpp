// CSoundEmitter::QueryPlaying(CSoundEventManager* manager) -- always true
// Leaf: ?QueryPlaying@CSoundEmitter@@UAE_NPAUCSoundEventManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37AB0, 5 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 11 of the table 0x012B5370. Class: libpk/CSoundEmitter.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ?ReturnTrue_00c37ab0@T@@QAE_NH@Z.
#include "libpk/CSoundEmitter.h"

bool CSoundEmitter::QueryPlaying(CSoundEventManager* manager)
{
    return true;
}

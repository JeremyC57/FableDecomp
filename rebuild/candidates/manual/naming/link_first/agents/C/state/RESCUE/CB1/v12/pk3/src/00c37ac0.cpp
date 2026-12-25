// CSoundEmitter::GetPlaybackKind(CSoundEventManager* manager) -- always 2
// Leaf: ?GetPlaybackKind@CSoundEmitter@@UAEJPAUCSoundEventManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37AC0, 8 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 10 of the table 0x012B5370. Class: libpk/CSoundEmitter.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ?ReturnConstant_00c37ac0@T@@QAEHH@Z.
#include "libpk/CSoundEmitter.h"

long CSoundEmitter::GetPlaybackKind(CSoundEventManager* manager)
{
    return 2;
}

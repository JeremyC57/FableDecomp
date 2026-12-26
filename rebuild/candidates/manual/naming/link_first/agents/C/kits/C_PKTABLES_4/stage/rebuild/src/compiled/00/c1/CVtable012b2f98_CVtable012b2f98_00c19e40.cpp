// PKCEventTriggers::PKCEventTriggers(CSoundSystem* owner) -- stores the class table 0x012B2F98 and keeps the owner at +4
// Leaf: ??0PKCEventTriggers@@QAE@PAUCSoundSystem@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C19E40, 18 bytes: mov eax,ecx ; mov ecx,[esp+4] ; mov dword ptr [eax],offset vftable(0x012B2F98) ; mov [eax+4],ecx ; ret 4.
//   Called at 0x00C09682, where the sound system builds its parts. Table (kit C_PKTABLES_4): all eight slots, through libpk/PKCEventTriggers.h.
// Descriptive: libpk has no PDB; the class is named after the interface LHA::CEventTriggers, which has these eight slots in both PDBs.
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ??0CVtable_012b2f98@@QAE@PAX@Z.
#include "libpk/PKCEventTriggers.h"

PKCEventTriggers::PKCEventTriggers(CSoundSystem* owner)
    : m_pOwner(owner)
{
}

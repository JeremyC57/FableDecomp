// CResourceRegistry::CResourceRegistry(PKCDeferredBank* system, LHA::CGameMap* map) -- the map system of the atmospheres, with four empty lists
// Leaf: ??0CResourceRegistry@@QAE@PAVPKCDeferredBank@@PAVCGameMap@LHA@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2A8C0, 228 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the tables 0x012B4460, 0x012B4268, 0x012B42B0 and 0x012B42F8 for its members; the only caller is the constructor of the atmosphere system 0x00C14E40. Class: libpk/CResourceRegistry.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ??0CTCDPhysicalObstruction_00c2a8c0@@QAE@PAX0@Z.
#include "libpk/CResourceRegistry.h"

CResourceRegistry::CResourceRegistry(PKCDeferredBank* system, LHA::CGameMap* map)
    : m_pSystem(system), m_bDirty(true), m_cursors(0), m_sounds(0), m_byHandle(0), m_byOwner(0), m_blendTime(0.0f), m_bMuted(false), m_bFrozen(false), m_bSFXRangeOverrides(true), m_pGameMap(map)
{
}

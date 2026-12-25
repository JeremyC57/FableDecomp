// CInstanceRegistry::CInstanceRegistry(PKCDeferredBank* system) -- what the atmospheres have started, with two empty lists
// Leaf: ??0CInstanceRegistry@@QAE@PAVPKCDeferredBank@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2BD90, 128 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the tables 0x012B45E8 and 0x012B4510 for its members; the only caller is the constructor of the atmosphere system 0x00C14E40. Class: libpk/CResourceRegistry.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ??0CTCDiceGame_00c2bd90@@QAE@PAX@Z.
#include "libpk/CResourceRegistry.h"

CInstanceRegistry::CInstanceRegistry(PKCDeferredBank* system)
    : m_pSystem(system), m_bySource(0), m_byKey(0)
{
}

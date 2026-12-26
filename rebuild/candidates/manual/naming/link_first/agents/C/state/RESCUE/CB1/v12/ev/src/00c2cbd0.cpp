// CSoundAtmos::CSoundAtmos(PKCDeferredBank*) -- an atmosphere without channels that no fader setting changes; adds itself to the system's list
// Leaf: ??0CSoundAtmos@@QAE@PAVPKCDeferredBank@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2CBD0, 132 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B46FC, the implementation of LHA::CAtmos (type records of FableWin.pdb and Ego_r.pdb). PKCDeferredBank's member 0x00C14C40 (LHA::CAtmosSystem::NewAtmos) makes it.
// Naming (kit C_EVENT_LISTS_1, 2026-12-26): the self was ??0CEventScript@@QAE@PAUCScriptOwner@@@Z.
// The unit also emits the inline destructors and the deleting destructors of the class, its bases and its members: they are thin rows of it.
#include "libpk/CSoundAtmos.h"

CSoundAtmos::CSoundAtmos(PKCDeferredBank* system)
    : m_pSystem(system), m_channels(0)
{
    m_pSystem->m_atmospheres.Add(this);
}

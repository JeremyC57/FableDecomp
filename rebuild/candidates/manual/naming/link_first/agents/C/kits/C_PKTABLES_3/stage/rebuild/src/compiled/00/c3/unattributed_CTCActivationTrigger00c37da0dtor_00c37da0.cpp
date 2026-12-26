// CSoundEmitter::~CSoundEmitter() -- deletes its ambient sources and leaves the three lists
// Leaf: ??1CSoundEmitter@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37DA0, 199 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Counterpart of the constructor 0x00C37C90. Class: libpk/CSoundEmitter.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ??1CTCActivationTrigger_00c37da0@@QAE@XZ.
#define FABLE_RETAIL_CSOUNDEMITTER_LIFETIME
#include "libpk/CSoundEmitter.h"
#include "libpk/CResourceRegistry.h"

CSoundEmitter::~CSoundEmitter()
{
    CAmbientSource* entry = m_entries.GetFirst();
    while (entry) {
        DestroyEntry(entry->m_pDefinition);
        entry = m_entries.GetFirst();
    }
    m_pOwner->m_byKey.Remove(this);
    GetSoundControls(m_pOwner->m_pSystem).Remove(this);
    m_pOwner->m_bySource.Remove(this);
}

// CSoundAtmos::~CSoundAtmos() -- deletes the channels that are left, then takes itself out of the system's list
// Leaf: ??1CSoundAtmos@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2CC60, 154 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Called by the deleting destructor 0x00C2D0A0, slot 7 of the table 0x012B46FC.
// Naming (kit C_EVENT_LISTS_1, 2026-12-26): the self was ??1CEventScript@@UAE@XZ.
#include "libpk/CSoundAtmos.h"

CSoundAtmos::~CSoundAtmos()
{
    CSoundAtmosChannel* channel;
    while ((channel = m_channels.GetFirst()) != 0)
        DeleteChannel(channel);
    m_pSystem->m_atmospheres.Remove(this);
}

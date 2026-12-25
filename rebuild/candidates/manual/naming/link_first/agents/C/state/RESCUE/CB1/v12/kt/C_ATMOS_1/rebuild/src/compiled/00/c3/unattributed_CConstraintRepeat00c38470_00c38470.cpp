// CSoundAtmosChannel::~CSoundAtmosChannel() -- takes the channel out of the system's list (+0x40) and out of its atmosphere's list (+8)
// Leaf: ??1CSoundAtmosChannel@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38470, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Called by the deleting destructor 0x00C38680, slot 3 of the table 0x012B53B0.
// Naming (kit C_ATMOS_1, 2026-12-23): the self was ??1CConstraintRepeat_00c38470@@QAE@XZ.
#include "libpk/CSoundAtmos.h"

CSoundAtmosChannel::~CSoundAtmosChannel()
{
    m_pAtmos->m_pSystem->m_channels.Remove(this);
    m_pAtmos->m_channels.Remove(this);
}

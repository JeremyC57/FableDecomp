// CSoundAtmosChannel::CSoundAtmosChannel(CSoundAtmos*, CDriverGroup*, float) -- a channel that plays a group of drivers with a gain; adds itself to its atmosphere's list (+8) and to the system's (+0x40)
// Leaf: ??0CSoundAtmosChannel@@QAE@PAVCSoundAtmos@@PAUCDriverGroup@@M@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38570, 137 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B53B0, the implementation of LHA::CChannel (type records of FableWin.pdb and Ego_r.pdb). CSoundAtmos::NewChannel 0x00C2C7E0 makes it.
// Naming (kit C_ATMOS_1, 2026-12-23): the self was ??0CConstraintRepeat_00c38470@@QAE@PAUCProgram_00c38470@@PAXM@Z.
// The unit also emits the deleting destructor 0x00C38680, an Option S thin row of it (no home change: it is compiler-generated).
#define FABLE_RETAIL_FLAG_OVERRIDE_DESTRUCTOR_DECLARED
#include "libpk/CSoundAtmos.h"

CSoundAtmosChannel::CSoundAtmosChannel(CSoundAtmos* atmos, CDriverGroup* group, float gain)
    : m_pAtmos(atmos), m_pGroup(group)
{
    m_gain.SetImmediate(gain);
    m_pAtmos->m_channels.Add(this);
    m_pAtmos->m_pSystem->m_channels.Add(this);
}

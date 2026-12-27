// CFlagOverride::CFlagOverride() -- no fader is set yet: both masks and both values are 0
// Leaf: ??0CFlagOverride@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2C6B0, 27 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B4630, whose slots are those of LHA::CMixerConfiguration.
// Naming (kit C_EVENT_LISTS_1, 2026-12-26): the class now comes from libpk/CSoundAtmos.h; its base was CFlagOverrideBase, a model of this row.
// The unit also emits the deleting destructors 0x00C2C6E0 and 0x00C147B0: they are Option S thin rows of it (no home change: both are compiler-generated).
#include "libpk/CSoundAtmos.h"

CFlagOverride::CFlagOverride()
    : m_pitchMask(0), m_pitchValue(0), m_gainMask(0), m_gainValue(0)
{
}

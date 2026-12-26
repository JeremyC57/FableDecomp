// CSoundAtmos::GetMixerConfiguration() -- the mixer settings at +0x38
// Leaf: ?GetMixerConfiguration@CSoundAtmos@@UAEPAVCMixerConfiguration@LHA@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2C730, 4 bytes.
// Identity: slot 5 of LHA::CAtmos (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B46FC; the class name CSoundAtmos is descriptive.
// Naming (kit C_EVENT_LISTS_1, 2026-12-26): the self was ?GetMemberAddress_00c2c730@T@@QAEPAUSub@@XZ.
#include "libpk/CSoundAtmos.h"

LHA::CMixerConfiguration* CSoundAtmos::GetMixerConfiguration()
{
    return &m_mixer;
}

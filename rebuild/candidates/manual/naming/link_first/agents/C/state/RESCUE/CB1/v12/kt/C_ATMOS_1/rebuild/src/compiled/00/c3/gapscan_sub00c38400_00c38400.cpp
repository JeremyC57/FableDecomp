// CSoundAtmosChannel::GetMixerConfiguration() -- the mixer settings at +0x40
// Leaf: ?GetMixerConfiguration@CSoundAtmosChannel@@UAEPAVCMixerConfiguration@LHA@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38400, 4 bytes.
// Identity: slot 2 of LHA::CChannel (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B53B0; the class name CSoundAtmosChannel is descriptive.
// Naming (kit C_ATMOS_1, 2026-12-23): the self was ?GetMixerConfiguration@CConstraintRepeat_00c38470@@UAEPAXXZ.
#include "libpk/CSoundAtmos.h"

LHA::CMixerConfiguration* CSoundAtmosChannel::GetMixerConfiguration()
{
    return &m_mixer;
}

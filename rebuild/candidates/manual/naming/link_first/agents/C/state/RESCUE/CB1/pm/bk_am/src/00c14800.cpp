// PKCDeferredBank::GetAmbientMixerConfiguration() -- the fader settings for ambient sounds
// Leaf: ?GetAmbientMixerConfiguration@PKCDeferredBank@@UAEPAVCMixerConfiguration@LHA@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C14800, 7 bytes.
// Identity: slot 12 of LHA::CAtmosSystem (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B29F8; the class name PKCDeferredBank is descriptive.
// Naming (kit C_ATMOS_2, 2026-12-23): the self was ?GetMemberAddress_00c14800@T@@QAEPAUSub@@XZ.
#include "libpk/CSoundAtmos.h"

LHA::CMixerConfiguration* PKCDeferredBank::GetAmbientMixerConfiguration()
{
    return &m_ambientMixer;
}

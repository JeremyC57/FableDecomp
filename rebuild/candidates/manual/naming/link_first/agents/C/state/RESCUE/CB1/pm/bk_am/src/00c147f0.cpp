// PKCDeferredBank::GetGeneralMixerConfiguration() -- the fader settings for everything the atmospheres play
// Leaf: ?GetGeneralMixerConfiguration@PKCDeferredBank@@UAEPAVCMixerConfiguration@LHA@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C147F0, 4 bytes.
// Identity: slot 11 of LHA::CAtmosSystem (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B29F8; the class name PKCDeferredBank is descriptive.
// Naming (kit C_ATMOS_2, 2026-12-23): the self was ?GetMemberAddress_00c147f0@T@@QAEPAUSub@@XZ.
#include "libpk/CSoundAtmos.h"

LHA::CMixerConfiguration* PKCDeferredBank::GetGeneralMixerConfiguration()
{
    return &m_generalMixer;
}

// PKCDeferredBank::DeleteMe() -- the sound system deletes its atmosphere system, this object
// Leaf: ?DeleteMe@PKCDeferredBank@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C14C30, 8 bytes.
// Identity: slot 10 of LHA::CAtmosSystem (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B29F8; the class name PKCDeferredBank is descriptive.
// Naming (kit C_ATMOS_1, 2026-12-26): the self was ?ForwardToMember_00c14c30@T@@QAEXXZ.
#define FABLE_RETAIL_CSOUNDSYSTEM_ATMOS_CLASS
#include "libpk/CSoundAtmos.h"
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#include "libpk/CSoundSystem.h"

void PKCDeferredBank::DeleteMe()
{
    m_pSoundSystem->DeleteAtmosSystem();
}

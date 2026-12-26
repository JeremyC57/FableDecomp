// PKCDeferredBank::NewAtmos() -- a new atmosphere of this system, without channels; the atmosphere adds itself to the list
// Leaf: ?NewAtmos@PKCDeferredBank@@UAEPAVCAtmos@LHA@@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C14C40, 93 bytes.
// Identity: slot 14 of LHA::CAtmosSystem (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B29F8; the class name PKCDeferredBank is descriptive.
// Naming (kit C_ATMOS_2, 2026-12-23): the self was ?Clone@CCombatActionBase@N_00c2cbd0@@QAEPAU12@XZ.
#include "libpk/CSoundAtmos.h"

LHA::CAtmos* PKCDeferredBank::NewAtmos()
{
    return new CSoundAtmos(this);
}

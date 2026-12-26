// PKCDeferredBank::DeleteAtmos(LHA::CAtmos*) -- takes everything of an atmosphere out of the map system and out of what is playing, then deletes it
// Leaf: ?DeleteAtmos@PKCDeferredBank@@QAEXPAVCAtmos@LHA@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C14A50, 44 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Called by CSoundAtmos::DeleteMe 0x00C2C750 and by the destructor 0x00C14F90; it deletes its argument through slot 7, ~CAtmos in the type record of LHA::CAtmos.
#include "libpk/CSoundAtmos.h"
#include "libpk/CResourceRegistry.h"

void PKCDeferredBank::DeleteAtmos(LHA::CAtmos* atmos)
{
    m_pResources->ReleaseOwnerEntries(atmos);
    m_pInstances->DestroyOwnerInstances(atmos);
    delete atmos;
}

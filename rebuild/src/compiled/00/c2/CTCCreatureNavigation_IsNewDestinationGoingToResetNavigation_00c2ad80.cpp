// PKCTRList<CSoundResource>::Add -- the list forwards to its container implementation (+4)
// Leaf: ?Add@?$PKCTRList@UCSoundResource@@@@UAEXPAUCSoundResource@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2AD80, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 9 of the abstract table 0x012B4190.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?Add_00c2ad80@T@@QAEXH@Z.
#include "libpk/PKCTRList.h"

struct CSoundResource;

template <class T> void PKCTRList<T>::Add(T* item)
{
    m_pImpl->Add(this, item);
}

template void PKCTRList<CSoundResource>::Add(CSoundResource* item);

// PKCTRList<CSoundControl>::Add -- the list forwards to its container implementation (+4)
// Leaf: ?Add@?$PKCTRList@VCSoundControl@@@@UAEXPAVCSoundControl@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C236C0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 9 of the abstract table 0x012B3978.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?Add_00c236c0@T@@QAEXH@Z.
#include "libpk/PKCTRList.h"

class CSoundControl;

template <class T> void PKCTRList<T>::Add(T* item)
{
    m_pImpl->Add(this, item);
}

template void PKCTRList<CSoundControl>::Add(CSoundControl* item);

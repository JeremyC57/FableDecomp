// PKCTRList<CCodaPlayback>::Add -- the list forwards to its container implementation (+4)
// Leaf: ?Add@?$PKCTRList@UCCodaPlayback@@@@UAEXPAUCCodaPlayback@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C238E0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 9 of the abstract table 0x012B39F8.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?Add_00c238e0@T@@QAEXH@Z.
#include "libpk/PKCTRList.h"

struct CCodaPlayback;

template <class T> void PKCTRList<T>::Add(T* item)
{
    m_pImpl->Add(this, item);
}

template void PKCTRList<CCodaPlayback>::Add(CCodaPlayback* item);

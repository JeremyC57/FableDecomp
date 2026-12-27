// PKCTRList<CResourceWorld>::Add -- the list forwards to its container implementation (+4)
// Leaf: ?Add@?$PKCTRList@UCResourceWorld@@@@UAEXPAUCResourceWorld@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2AE90, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 9 of the abstract table 0x012B41D0.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?Add_00c2ae90@T@@QAEXH@Z.
#include "libpk/PKCTRList.h"

struct CResourceWorld;

template <class T> void PKCTRList<T>::Add(T* item)
{
    m_pImpl->Add(this, item);
}

template void PKCTRList<CResourceWorld>::Add(CResourceWorld* item);

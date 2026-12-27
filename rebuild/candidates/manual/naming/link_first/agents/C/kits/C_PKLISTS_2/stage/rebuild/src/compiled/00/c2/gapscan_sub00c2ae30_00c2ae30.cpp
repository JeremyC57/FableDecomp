// PKCTRList<CResourceWorld>::MorphToArray -- the list forwards to its container implementation (+4)
// Leaf: ?MorphToArray@?$PKCTRList@UCResourceWorld@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2AE30, 12 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 5 of the abstract table 0x012B41D0.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?MorphToArray_00c2ae30@T@@QAEXXZ.
#include "libpk/PKCTRList.h"

struct CResourceWorld;

template <class T> void PKCTRList<T>::MorphToArray()
{
    m_pImpl->MorphToArray(this);
}

template void PKCTRList<CResourceWorld>::MorphToArray();

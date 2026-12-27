// PKCTRList<CResourceWorld>::MorphToTree -- the list forwards to its container implementation (+4)
// Leaf: ?MorphToTree@?$PKCTRList@UCResourceWorld@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2AE40, 12 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 6 of the abstract table 0x012B41D0.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?MorphToTree_00c2ae40@T@@QAEXXZ.
#include "libpk/PKCTRList.h"

struct CResourceWorld;

template <class T> void PKCTRList<T>::MorphToTree()
{
    m_pImpl->MorphToTree(this);
}

template void PKCTRList<CResourceWorld>::MorphToTree();

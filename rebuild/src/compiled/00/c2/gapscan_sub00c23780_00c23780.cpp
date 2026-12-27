// PKCTRList<CSoundEvent>::MorphToTree -- the list forwards to its container implementation (+4)
// Leaf: ?MorphToTree@?$PKCTRList@UCSoundEvent@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C23780, 12 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 6 of the abstract table 0x012B39B8.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?MorphToTree_00c23780@T@@QAEXXZ.
#include "libpk/PKCTRList.h"

struct CSoundEvent;

template <class T> void PKCTRList<T>::MorphToTree()
{
    m_pImpl->MorphToTree(this);
}

template void PKCTRList<CSoundEvent>::MorphToTree();

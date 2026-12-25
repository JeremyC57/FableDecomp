// PKCTRList<CSoundResource>::MorphToTree -- the list forwards to its container implementation (+4)
// Leaf: ?MorphToTree@?$PKCTRList@UCSoundResource@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2AD30, 12 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 6 of the abstract table 0x012B4190.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?MorphToTree_00c2ad30@T@@QAEXXZ.
#include "libpk/PKCTRList.h"

struct CSoundResource;

template <class T> void PKCTRList<T>::MorphToTree()
{
    m_pImpl->MorphToTree(this);
}

template void PKCTRList<CSoundResource>::MorphToTree();

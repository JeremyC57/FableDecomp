// PKCTRList<CSoundControl>::MorphToTree -- the list forwards to its container implementation (+4)
// Leaf: ?MorphToTree@?$PKCTRList@VCSoundControl@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C23670, 12 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 6 of the abstract table 0x012B3978.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?MorphToTree_00c23670@T@@QAEXXZ.
#include "libpk/PKCTRList.h"

class CSoundControl;

template <class T> void PKCTRList<T>::MorphToTree()
{
    m_pImpl->MorphToTree(this);
}

template void PKCTRList<CSoundControl>::MorphToTree();

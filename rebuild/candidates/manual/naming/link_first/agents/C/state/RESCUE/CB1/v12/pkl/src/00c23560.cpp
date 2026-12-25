// PKCTRList<CPooledResource>::MorphToTree -- the list forwards to its container implementation (+4)
// Leaf: ?MorphToTree@?$PKCTRList@VCPooledResource@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C23560, 12 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 6 of the abstract table 0x012B3938.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?MorphToTree_00c23560@T@@QAEXXZ.
#include "libpk/PKCTRList.h"

class CPooledResource;

template <class T> void PKCTRList<T>::MorphToTree()
{
    m_pImpl->MorphToTree(this);
}

template void PKCTRList<CPooledResource>::MorphToTree();

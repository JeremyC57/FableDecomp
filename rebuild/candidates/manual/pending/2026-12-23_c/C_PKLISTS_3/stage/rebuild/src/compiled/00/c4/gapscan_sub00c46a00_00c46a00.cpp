// PKCTRList<SRegionNode>::MorphToTree -- the list forwards to its container implementation (+4)
// Leaf: ?MorphToTree@?$PKCTRList@USRegionNode@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C46A00, 12 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 6 of the abstract table 0x012B7D68.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ?MorphToTree_00c46a00@T@@QAEXXZ.
#include "libpk/PKCTRList.h"

struct SRegionNode;

template <class T> void PKCTRList<T>::MorphToTree()
{
    m_pImpl->MorphToTree(this);
}

template void PKCTRList<SRegionNode>::MorphToTree();

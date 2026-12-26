// PKCTRList<SRegionNode>::Add -- the list forwards to its container implementation (+4)
// Leaf: ?Add@?$PKCTRList@USRegionNode@@@@UAEXPAUSRegionNode@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C46A50, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 9 of the abstract table 0x012B7D68.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ?Add_00c46a50@T@@QAEXH@Z.
#include "libpk/PKCTRList.h"

struct SRegionNode;

template <class T> void PKCTRList<T>::Add(T* item)
{
    m_pImpl->Add(this, item);
}

template void PKCTRList<SRegionNode>::Add(SRegionNode* item);

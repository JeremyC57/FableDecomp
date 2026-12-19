// PKCTRList<SRegionNode>::MorphToTree -- the list forwards to its container implementation (+4): container slot 3 (+0x0C), the list itself first
// Leaf: ?MorphToTree@?$PKCTRList@USRegionNode@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C46A00.
// Identity (descriptive; libpk has no PDB or RTTI): slot 6 of PKCTRList<SRegionNode>'s abstract vtable 0x012B7D68 (stored by its
//   constructor 0x00C469D0; slot 4 its deleting destructor 0x00C46AC0, slot 11 the landed GetFirst 0x00C46A70). The member is the libpk/PKCTRList.h slot-6 forwarder (slot map
//   there); body as the landed PKCTRList<CListItem> instance of the same member. Was a shared stand-in.
#include "libpk/PKCTRList.h"

struct SRegionNode;              // the item type of this list instance (as the landed PKCTRList<SRegionNode>::GetFirst 0x00C46A70)

template<class T> void PKCTRList<T>::MorphToTree()
{
    m_pImpl->MorphToTree(this);
}

template void PKCTRList<SRegionNode>::MorphToTree();

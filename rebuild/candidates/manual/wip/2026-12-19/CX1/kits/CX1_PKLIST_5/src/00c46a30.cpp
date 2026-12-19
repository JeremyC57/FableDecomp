// PKCTRList<SRegionNode>::Remove -- the list forwards to its container implementation (+4): container slot 6 (+0x18), the list itself first
// Leaf: ?Remove@?$PKCTRList@USRegionNode@@@@UAEXPAUSRegionNode@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C46A30.
// Identity (descriptive; libpk has no PDB or RTTI): slot 8 of PKCTRList<SRegionNode>'s abstract vtable 0x012B7D68 (stored by its
//   constructor 0x00C469D0; slot 4 its deleting destructor 0x00C46AC0, slot 11 the landed GetFirst 0x00C46A70). The member is the libpk/PKCTRList.h slot-8 forwarder (slot map
//   there); body as the landed PKCTRList<CListItem> instance of the same member. Was a shared stand-in.
#include "libpk/PKCTRList.h"

struct SRegionNode;              // the item type of this list instance (as the landed PKCTRList<SRegionNode>::GetFirst 0x00C46A70)

template<class T> void PKCTRList<T>::Remove(T* item)
{
    m_pImpl->Remove(this, item);
}

template void PKCTRList<SRegionNode>::Remove(SRegionNode* item);

// PKCTRList<SRegionNode>::Remove -- the list forwards to its container implementation (+4): container slot 6 (+0x18) Remove(owner, item)
// Leaf: ?Remove@?$PKCTRList@USRegionNode@@@@UAEXPAUSRegionNode@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C46A30, thiscall, `ret 4`.
// Identity (descriptive; libpk has no PDB or RTTI): slot 8 of the PKCTRList<SRegionNode> vtable 0x012B7D68. The member is the libpk/PKCTRList.h
//   slot-8 forwarder (slot map there); the item type is the one of item type from landed descriptive GetFirst..GetCount in slots 11 to 15 of the same table (slot 10 is a stand-in). Every list instance has its own
//   byte-identical copy; the table separates them. Was a propagated CTCCreatureNavigation label.
#include "libpk/PKCTRList.h"

struct SRegionNode;

template<class T> void PKCTRList<T>::Remove(T* item)
{
    m_pImpl->Remove(this, item);
}

template void PKCTRList<SRegionNode>::Remove(SRegionNode* item);

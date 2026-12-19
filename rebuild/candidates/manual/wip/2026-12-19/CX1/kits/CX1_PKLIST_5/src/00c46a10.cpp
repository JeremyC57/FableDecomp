// PKCTRList<SRegionNode>::Find -- the list forwards to its container implementation (+4): container slot 7 (+0x1C), the list itself first
// Leaf: ?Find@?$PKCTRList@USRegionNode@@@@UAEPAUSRegionNode@@PBU2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C46A10.
// Identity (descriptive; libpk has no PDB or RTTI): slot 7 of PKCTRList<SRegionNode>'s abstract vtable 0x012B7D68 (stored by its
//   constructor 0x00C469D0; slot 4 its deleting destructor 0x00C46AC0, slot 11 the landed GetFirst 0x00C46A70). The member is the libpk/PKCTRList.h slot-7 forwarder (slot map
//   there); body as the landed PKCTRList<CListItem> instance of the same member. Was a shared stand-in.
#include "libpk/PKCTRList.h"

struct SRegionNode;              // the item type of this list instance (as the landed PKCTRList<SRegionNode>::GetFirst 0x00C46A70)

template<class T> T* PKCTRList<T>::Find(const T* item)
{
    return static_cast<T*>(m_pImpl->Find(this, item));
}

template SRegionNode* PKCTRList<SRegionNode>::Find(const SRegionNode* item);

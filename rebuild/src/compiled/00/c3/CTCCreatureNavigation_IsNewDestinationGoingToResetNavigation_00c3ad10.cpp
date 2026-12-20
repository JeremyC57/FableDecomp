// PKCTRList<SDriverIndexNode>::Find -- the list forwards to its container implementation (+4): container slot 7 (+0x1C), the list itself first
// Leaf: ?Find@?$PKCTRList@USDriverIndexNode@@@@UAEPAUSDriverIndexNode@@PBU2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3AD10.
// Identity (descriptive; libpk has no PDB or RTTI): slot 7 of PKCTRList<SDriverIndexNode>'s abstract vtable 0x012B54E8 (stored by its
//   constructor 0x00C3ACD0; slot 4 its deleting destructor 0x00C3ADC0, slot 11 the landed GetFirst 0x00C3AD70). The member is the libpk/PKCTRList.h slot-7 forwarder (slot map
//   there); body as the landed PKCTRList<CListItem> instance of the same member. Was a shared stand-in.
#include "libpk/PKCTRList.h"

struct SDriverIndexNode;         // the item type of this list instance (as the landed PKCTRList<SDriverIndexNode>::GetFirst 0x00C3AD70)

template<class T> T* PKCTRList<T>::Find(const T* item)
{
    return static_cast<T*>(m_pImpl->Find(this, item));
}

template SDriverIndexNode* PKCTRList<SDriverIndexNode>::Find(const SDriverIndexNode* item);

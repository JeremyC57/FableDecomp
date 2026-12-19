// PKCTRList<SDriverIndexNode>::Add -- the list forwards to its container implementation (+4): container slot 5 (+0x14), the list itself first
// Leaf: ?Add@?$PKCTRList@USDriverIndexNode@@@@UAEXPAUSDriverIndexNode@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3AD50.
// Identity (descriptive; libpk has no PDB or RTTI): slot 9 of PKCTRList<SDriverIndexNode>'s abstract vtable 0x012B54E8 (stored by its
//   constructor 0x00C3ACD0; slot 4 its deleting destructor 0x00C3ADC0, slot 11 the landed GetFirst 0x00C3AD70). The member is the libpk/PKCTRList.h slot-9 forwarder (slot map
//   there); body as the landed PKCTRList<CListItem> instance of the same member. Was a shared stand-in.
#include "libpk/PKCTRList.h"

struct SDriverIndexNode;         // the item type of this list instance (as the landed PKCTRList<SDriverIndexNode>::GetFirst 0x00C3AD70)

template<class T> void PKCTRList<T>::Add(T* item)
{
    m_pImpl->Add(this, item);
}

template void PKCTRList<SDriverIndexNode>::Add(SDriverIndexNode* item);

// PKCTRList<CEvent>::Add -- the list forwards to its container implementation (+4): container slot 5 (+0x14), the list itself first
// Leaf: ?Add@?$PKCTRList@UCEvent@@@@UAEXPAUCEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C15200.
// Identity (descriptive; libpk has no PDB or RTTI): slot 9 of PKCTRList<CEvent>'s abstract vtable 0x012B2848 (stored by its
//   constructor 0x00C15180; slot 4 its deleting destructor 0x00C15270, slot 11 the landed GetFirst 0x00C15220). The member is the libpk/PKCTRList.h slot-9 forwarder (slot map
//   there); body as the landed PKCTRList<CListItem> instance of the same member. Was a shared stand-in.
#include "libpk/PKCTRList.h"

struct CEvent;                   // the item type of this list instance (as the landed PKCTRList<CEvent>::GetFirst 0x00C15220)

template<class T> void PKCTRList<T>::Add(T* item)
{
    m_pImpl->Add(this, item);
}

template void PKCTRList<CEvent>::Add(CEvent* item);

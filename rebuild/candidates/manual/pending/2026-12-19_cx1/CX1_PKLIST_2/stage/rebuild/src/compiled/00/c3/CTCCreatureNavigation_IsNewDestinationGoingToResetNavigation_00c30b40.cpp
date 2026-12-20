// PKCTRList<CLoadMessage>::Add -- the list forwards to its container implementation (+4): container slot 5 (+0x14), the list itself first
// Leaf: ?Add@?$PKCTRList@UCLoadMessage@@@@UAEXPAUCLoadMessage@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C30B40.
// Identity (descriptive; libpk has no PDB or RTTI): slot 9 of PKCTRList<CLoadMessage>'s abstract vtable 0x012B4C30 (stored by its
//   constructor 0x00C30AC0; slot 4 its deleting destructor 0x00C30BB0, slot 11 the landed GetFirst 0x00C30B60). The member is the libpk/PKCTRList.h slot-9 forwarder (slot map
//   there); body as the landed PKCTRList<CListItem> instance of the same member. Was a shared stand-in.
#include "libpk/PKCTRList.h"

struct CLoadMessage;             // the item type of this list instance (as the landed PKCTRList<CLoadMessage>::GetFirst 0x00C30B60)

template<class T> void PKCTRList<T>::Add(T* item)
{
    m_pImpl->Add(this, item);
}

template void PKCTRList<CLoadMessage>::Add(CLoadMessage* item);

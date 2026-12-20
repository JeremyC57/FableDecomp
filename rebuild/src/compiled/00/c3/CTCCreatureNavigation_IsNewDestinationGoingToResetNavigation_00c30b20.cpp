// PKCTRList<CLoadMessage>::Remove -- the list forwards to its container implementation (+4): container slot 6 (+0x18), the list itself first
// Leaf: ?Remove@?$PKCTRList@UCLoadMessage@@@@UAEXPAUCLoadMessage@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C30B20.
// Identity (descriptive; libpk has no PDB or RTTI): slot 8 of PKCTRList<CLoadMessage>'s abstract vtable 0x012B4C30 (stored by its
//   constructor 0x00C30AC0; slot 4 its deleting destructor 0x00C30BB0, slot 11 the landed GetFirst 0x00C30B60). The member is the libpk/PKCTRList.h slot-8 forwarder (slot map
//   there); body as the landed PKCTRList<CListItem> instance of the same member. Was a shared stand-in.
#include "libpk/PKCTRList.h"

struct CLoadMessage;             // the item type of this list instance (as the landed PKCTRList<CLoadMessage>::GetFirst 0x00C30B60)

template<class T> void PKCTRList<T>::Remove(T* item)
{
    m_pImpl->Remove(this, item);
}

template void PKCTRList<CLoadMessage>::Remove(CLoadMessage* item);

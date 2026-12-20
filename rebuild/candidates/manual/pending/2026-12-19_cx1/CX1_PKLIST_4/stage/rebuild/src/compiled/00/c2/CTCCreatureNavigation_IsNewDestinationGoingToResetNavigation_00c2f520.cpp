// PKCTRList<SSampleHeader>::Add -- the list forwards to its container implementation (+4): container slot 5 (+0x14), the list itself first
// Leaf: ?Add@?$PKCTRList@USSampleHeader@@@@UAEXPAUSSampleHeader@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2F520.
// Identity (descriptive; libpk has no PDB or RTTI): slot 9 of PKCTRList<SSampleHeader>'s abstract vtable 0x012B4998 (stored by its
//   constructor 0x00C2F4A0; slot 4 its deleting destructor 0x00C2F590, slot 11 the landed GetFirst 0x00C2F540). The member is the libpk/PKCTRList.h slot-9 forwarder (slot map
//   there); body as the landed PKCTRList<CListItem> instance of the same member. Was a shared stand-in.
#include "libpk/PKCTRList.h"

struct SSampleHeader;            // the item type of this list instance (as the landed PKCTRList<SSampleHeader>::GetFirst 0x00C2F540)

template<class T> void PKCTRList<T>::Add(T* item)
{
    m_pImpl->Add(this, item);
}

template void PKCTRList<SSampleHeader>::Add(SSampleHeader* item);

// PKCTRList<CAmbientChannel>::Remove -- the list forwards to its container implementation (+4): container slot 6 (+0x18), the list itself first
// Leaf: ?Remove@?$PKCTRList@VCAmbientChannel@@@@UAEXPAVCAmbientChannel@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C47770.
// Identity (descriptive; libpk has no PDB or RTTI): slot 8 of PKCTRList<CAmbientChannel>'s abstract vtable 0x012B7EA8 (stored by its
//   constructor 0x00C47710; slot 4 its deleting destructor 0x00C47800, slot 11 the landed GetFirst 0x00C477B0). The member is the libpk/PKCTRList.h slot-8 forwarder (slot map
//   there); body as the landed PKCTRList<CListItem> instance of the same member. Was a shared stand-in.
#include "libpk/PKCTRList.h"

class CAmbientChannel;           // the item type of this list instance (as the landed PKCTRList<CAmbientChannel>::GetFirst 0x00C477B0)

template<class T> void PKCTRList<T>::Remove(T* item)
{
    m_pImpl->Remove(this, item);
}

template void PKCTRList<CAmbientChannel>::Remove(CAmbientChannel* item);

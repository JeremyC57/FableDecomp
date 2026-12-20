// PKCTRList<CAmbientChannel>::Find -- the list forwards to its container implementation (+4): container slot 7 (+0x1C), the list itself first
// Leaf: ?Find@?$PKCTRList@VCAmbientChannel@@@@UAEPAVCAmbientChannel@@PBV2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C47750.
// Identity (descriptive; libpk has no PDB or RTTI): slot 7 of PKCTRList<CAmbientChannel>'s abstract vtable 0x012B7EA8 (stored by its
//   constructor 0x00C47710; slot 4 its deleting destructor 0x00C47800, slot 11 the landed GetFirst 0x00C477B0). The member is the libpk/PKCTRList.h slot-7 forwarder (slot map
//   there); body as the landed PKCTRList<CListItem> instance of the same member. Was a shared stand-in.
#include "libpk/PKCTRList.h"

class CAmbientChannel;           // the item type of this list instance (as the landed PKCTRList<CAmbientChannel>::GetFirst 0x00C477B0)

template<class T> T* PKCTRList<T>::Find(const T* item)
{
    return static_cast<T*>(m_pImpl->Find(this, item));
}

template CAmbientChannel* PKCTRList<CAmbientChannel>::Find(const CAmbientChannel* item);

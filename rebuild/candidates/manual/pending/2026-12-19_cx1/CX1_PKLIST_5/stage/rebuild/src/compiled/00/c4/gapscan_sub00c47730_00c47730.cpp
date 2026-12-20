// PKCTRList<CAmbientChannel>::MorphToArray -- the list forwards to its container implementation (+4): container slot 2 (+0x08), the list itself first
// Leaf: ?MorphToArray@?$PKCTRList@VCAmbientChannel@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C47730.
// Identity (descriptive; libpk has no PDB or RTTI): slot 5 of PKCTRList<CAmbientChannel>'s abstract vtable 0x012B7EA8 (stored by its
//   constructor 0x00C47710; slot 4 its deleting destructor 0x00C47800, slot 11 the landed GetFirst 0x00C477B0). The member is the libpk/PKCTRList.h slot-5 forwarder (slot map
//   there); body as the landed PKCTRList<CListItem> instance of the same member. Was a shared stand-in.
#include "libpk/PKCTRList.h"

class CAmbientChannel;           // the item type of this list instance (as the landed PKCTRList<CAmbientChannel>::GetFirst 0x00C477B0)

template<class T> void PKCTRList<T>::MorphToArray()
{
    m_pImpl->MorphToArray(this);
}

template void PKCTRList<CAmbientChannel>::MorphToArray();

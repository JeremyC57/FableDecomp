// PKCTRList<CAmbientTrigger>::MorphToArray -- the list forwards to its container implementation (+4): container slot 2 (+0x08), the list itself first
// Leaf: ?MorphToArray@?$PKCTRList@VCAmbientTrigger@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C47620.
// Identity (descriptive; libpk has no PDB or RTTI): slot 5 of PKCTRList<CAmbientTrigger>'s abstract vtable 0x012B7E68 (stored by its
//   constructor 0x00C47600; slot 4 its deleting destructor 0x00C476F0, slot 11 the landed GetFirst 0x00C476A0). The member is the libpk/PKCTRList.h slot-5 forwarder (slot map
//   there); body as the landed PKCTRList<CListItem> instance of the same member. Was a shared stand-in.
#include "libpk/PKCTRList.h"

class CAmbientTrigger;           // the item type of this list instance (as the landed PKCTRList<CAmbientTrigger>::GetFirst 0x00C476A0)

template<class T> void PKCTRList<T>::MorphToArray()
{
    m_pImpl->MorphToArray(this);
}

template void PKCTRList<CAmbientTrigger>::MorphToArray();

// PKCTRList<SDriverRecord>::MorphToArray -- the list forwards to its container implementation (+4): container slot 2 (+0x08), the list itself first
// Leaf: ?MorphToArray@?$PKCTRList@USDriverRecord@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2F5D0.
// Identity (descriptive; libpk has no PDB or RTTI): slot 5 of PKCTRList<SDriverRecord>'s abstract vtable 0x012B49D8 (stored by its
//   constructor 0x00C2F5B0; slot 4 its deleting destructor 0x00C2F6A0, slot 11 the landed GetFirst 0x00C2F650). The member is the libpk/PKCTRList.h slot-5 forwarder (slot map
//   there); body as the landed PKCTRList<CListItem> instance of the same member. Was a shared stand-in.
#include "libpk/PKCTRList.h"

struct SDriverRecord;            // the item type of this list instance (as the landed PKCTRList<SDriverRecord>::GetFirst 0x00C2F650)

template<class T> void PKCTRList<T>::MorphToArray()
{
    m_pImpl->MorphToArray(this);
}

template void PKCTRList<SDriverRecord>::MorphToArray();

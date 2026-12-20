// PKCTRList<CDriver>::MorphToArray -- the list forwards to its container implementation (+4): container slot 2 (+0x08), the list itself first
// Leaf: ?MorphToArray@?$PKCTRList@UCDriver@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F1A0.
// Identity (descriptive; libpk has no PDB or RTTI): slot 5 of PKCTRList<CDriver>'s abstract vtable 0x012B2288 (stored by its
//   constructor 0x00C0F180; slot 4 its deleting destructor 0x00C0F270, slot 11 the landed GetFirst 0x00C0F220). The member is the libpk/PKCTRList.h slot-5 forwarder (slot map
//   there); body as the landed PKCTRList<CListItem> instance of the same member. Was a shared stand-in.
#include "libpk/PKCTRList.h"

struct CDriver;                  // the item type of this list instance (as the landed PKCTRList<CDriver>::GetFirst 0x00C0F220)

template<class T> void PKCTRList<T>::MorphToArray()
{
    m_pImpl->MorphToArray(this);
}

template void PKCTRList<CDriver>::MorphToArray();

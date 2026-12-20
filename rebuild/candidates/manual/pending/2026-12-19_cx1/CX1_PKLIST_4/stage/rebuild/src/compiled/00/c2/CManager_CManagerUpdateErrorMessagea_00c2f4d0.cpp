// PKCTRList<SSampleHeader>::MorphToTree -- the list forwards to its container implementation (+4): container slot 3 (+0x0C), the list itself first
// Leaf: ?MorphToTree@?$PKCTRList@USSampleHeader@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2F4D0.
// Identity (descriptive; libpk has no PDB or RTTI): slot 6 of PKCTRList<SSampleHeader>'s abstract vtable 0x012B4998 (stored by its
//   constructor 0x00C2F4A0; slot 4 its deleting destructor 0x00C2F590, slot 11 the landed GetFirst 0x00C2F540). The member is the libpk/PKCTRList.h slot-6 forwarder (slot map
//   there); body as the landed PKCTRList<CListItem> instance of the same member. Was a shared stand-in.
#include "libpk/PKCTRList.h"

struct SSampleHeader;            // the item type of this list instance (as the landed PKCTRList<SSampleHeader>::GetFirst 0x00C2F540)

template<class T> void PKCTRList<T>::MorphToTree()
{
    m_pImpl->MorphToTree(this);
}

template void PKCTRList<SSampleHeader>::MorphToTree();

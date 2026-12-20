// PKCTRList<CBufferedSample>::MorphToTree -- the list forwards to its container implementation (+4): container slot 3 (+0x0C), the list itself first
// Leaf: ?MorphToTree@?$PKCTRList@UCBufferedSample@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F0A0.
// Identity (descriptive; libpk has no PDB or RTTI): slot 6 of PKCTRList<CBufferedSample>'s abstract vtable 0x012B2248 (stored by its
//   constructor 0x00C0F070; slot 4 its deleting destructor 0x00C0F160, slot 11 the landed GetFirst 0x00C0F110). The member is the libpk/PKCTRList.h slot-6 forwarder (slot map
//   there); body as the landed PKCTRList<CListItem> instance of the same member. Was a shared stand-in.
#include "libpk/PKCTRList.h"

struct CBufferedSample;          // the item type of this list instance (as the landed PKCTRList<CBufferedSample>::GetFirst 0x00C0F110)

template<class T> void PKCTRList<T>::MorphToTree()
{
    m_pImpl->MorphToTree(this);
}

template void PKCTRList<CBufferedSample>::MorphToTree();

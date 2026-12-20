// PKCTRList<SSampleIndexNode>::Add -- the list forwards to its container implementation (+4): container slot 5 (+0x14), the list itself first
// Leaf: ?Add@?$PKCTRList@USSampleIndexNode@@@@UAEXPAUSSampleIndexNode@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3B2E0.
// Identity (descriptive; libpk has no PDB or RTTI): slot 9 of PKCTRList<SSampleIndexNode>'s abstract vtable 0x012B55C0 (stored by its
//   constructor 0x00C3B260; slot 4 its deleting destructor 0x00C3B350, slot 11 the landed GetFirst 0x00C3B300). The member is the libpk/PKCTRList.h slot-9 forwarder (slot map
//   there); body as the landed PKCTRList<CListItem> instance of the same member. Was a shared stand-in.
#include "libpk/PKCTRList.h"

struct SSampleIndexNode;         // the item type of this list instance (as the landed PKCTRList<SSampleIndexNode>::GetFirst 0x00C3B300)

template<class T> void PKCTRList<T>::Add(T* item)
{
    m_pImpl->Add(this, item);
}

template void PKCTRList<SSampleIndexNode>::Add(SSampleIndexNode* item);

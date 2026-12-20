// PKCTRList<SSampleIndexNode>::Find -- the list forwards to its container implementation (+4): container slot 7 (+0x1C), the list itself first
// Leaf: ?Find@?$PKCTRList@USSampleIndexNode@@@@UAEPAUSSampleIndexNode@@PBU2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3B2A0.
// Identity (descriptive; libpk has no PDB or RTTI): slot 7 of PKCTRList<SSampleIndexNode>'s abstract vtable 0x012B55C0 (stored by its
//   constructor 0x00C3B260; slot 4 its deleting destructor 0x00C3B350, slot 11 the landed GetFirst 0x00C3B300). The member is the libpk/PKCTRList.h slot-7 forwarder (slot map
//   there); body as the landed PKCTRList<CListItem> instance of the same member. Was a shared stand-in.
#include "libpk/PKCTRList.h"

struct SSampleIndexNode;         // the item type of this list instance (as the landed PKCTRList<SSampleIndexNode>::GetFirst 0x00C3B300)

template<class T> T* PKCTRList<T>::Find(const T* item)
{
    return static_cast<T*>(m_pImpl->Find(this, item));
}

template SSampleIndexNode* PKCTRList<SSampleIndexNode>::Find(const SSampleIndexNode* item);

// PKCTRList<CBufferedSample>::Find -- the list forwards to its container implementation (+4): container slot 7 (+0x1C), the list itself first
// Leaf: ?Find@?$PKCTRList@UCBufferedSample@@@@UAEPAUCBufferedSample@@PBU2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F0B0.
// Identity (descriptive; libpk has no PDB or RTTI): slot 7 of PKCTRList<CBufferedSample>'s abstract vtable 0x012B2248 (stored by its
//   constructor 0x00C0F070; slot 4 its deleting destructor 0x00C0F160, slot 11 the landed GetFirst 0x00C0F110). The member is the libpk/PKCTRList.h slot-7 forwarder (slot map
//   there); body as the landed PKCTRList<CListItem> instance of the same member. Was a shared stand-in.
#include "libpk/PKCTRList.h"

struct CBufferedSample;          // the item type of this list instance (as the landed PKCTRList<CBufferedSample>::GetFirst 0x00C0F110)

template<class T> T* PKCTRList<T>::Find(const T* item)
{
    return static_cast<T*>(m_pImpl->Find(this, item));
}

template CBufferedSample* PKCTRList<CBufferedSample>::Find(const CBufferedSample* item);

// PKCTRList<CResourceEntry>::Remove -- the list forwards to its container implementation (+4): container slot 6 (+0x18) Remove(owner, item)
// Leaf: ?Remove@?$PKCTRList@UCResourceEntry@@@@UAEXPAUCResourceEntry@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2AE70, thiscall, `ret 4`.
// Identity (descriptive; libpk has no PDB or RTTI): slot 8 of the PKCTRList<CResourceEntry> vtable 0x012B41D0. The member is the libpk/PKCTRList.h
//   slot-8 forwarder (slot map there); the item type is the one of the landed ForEach 0x00C2B0D0 in slot 10 of the same table. Every list instance has its own
//   byte-identical copy; the table separates them. Was a propagated CTCCreatureNavigation label.
#include "libpk/PKCTRList.h"

struct CResourceEntry;

template<class T> void PKCTRList<T>::Remove(T* item)
{
    m_pImpl->Remove(this, item);
}

template void PKCTRList<CResourceEntry>::Remove(CResourceEntry* item);

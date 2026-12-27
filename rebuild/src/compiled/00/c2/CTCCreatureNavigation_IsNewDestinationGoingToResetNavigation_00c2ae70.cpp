// PKCTRList<CResourceWorld>::Remove -- the list forwards to its container implementation (+4): container slot 6 (+0x18) Remove(owner, item)
// Leaf: ?Remove@?$PKCTRList@UCResourceWorld@@@@UAEXPAUCResourceWorld@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2AE70, thiscall, `ret 4`.
// Identity (descriptive; libpk has no PDB or RTTI): slot 8 of the PKCTRList<CResourceWorld> vtable 0x012B41D0. The member is the libpk/PKCTRList.h
//   slot-8 forwarder (slot map there); the item type is the one of the landed ForEach 0x00C2B0D0 in slot 10 of the same table. Every list instance has its own
//   byte-identical copy; the table separates them. Was a propagated CTCCreatureNavigation label.
// Naming (kit C_RESWORLD_1, 2026-12-26): the self was ?Remove@?$PKCTRList@UCResourceEntry@@@@UAEXPAUCResourceEntry@@@Z; the lists over this table hold CResourceWorld (libpk/CResourceLists.h).
#include "libpk/PKCTRList.h"

struct CResourceWorld;

template<class T> void PKCTRList<T>::Remove(T* item)
{
    m_pImpl->Remove(this, item);
}

template void PKCTRList<CResourceWorld>::Remove(CResourceWorld* item);

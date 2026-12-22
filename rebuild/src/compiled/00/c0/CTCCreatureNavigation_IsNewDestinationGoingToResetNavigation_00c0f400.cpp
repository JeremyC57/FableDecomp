// PKCTRList<CDriverGroup>::Remove -- the list forwards to its container implementation (+4): container slot 6 (+0x18) Remove(owner, item)
// Leaf: ?Remove@?$PKCTRList@UCDriverGroup@@@@UAEXPAUCDriverGroup@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F400, thiscall, `ret 4`.
// Identity (descriptive; libpk has no PDB or RTTI): slot 8 of the PKCTRList<CDriverGroup> vtable 0x012B2308. The member is the libpk/PKCTRList.h
//   slot-8 forwarder (slot map there); the item type is the one of the landed ForEach 0x00C0FAE0 in slot 10 of the same table. Every list instance has its own
//   byte-identical copy; the table separates them. Was a propagated CTCCreatureNavigation label.
#include "libpk/PKCTRList.h"

struct CDriverGroup;

template<class T> void PKCTRList<T>::Remove(T* item)
{
    m_pImpl->Remove(this, item);
}

template void PKCTRList<CDriverGroup>::Remove(CDriverGroup* item);

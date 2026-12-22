// PKCTRList<CSoundControl>::Remove -- the list forwards to its container implementation (+4): container slot 6 (+0x18) Remove(owner, item)
// Leaf: ?Remove@?$PKCTRList@VCSoundControl@@@@UAEXPAVCSoundControl@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C236A0, thiscall, `ret 4`.
// Identity (descriptive; libpk has no PDB or RTTI): slot 8 of the PKCTRList<CSoundControl> vtable 0x012B3978. The member is the libpk/PKCTRList.h
//   slot-8 forwarder (slot map there); the item type is the one of the landed ForEach 0x00C243D0 in slot 10 of the same table. Every list instance has its own
//   byte-identical copy; the table separates them. Was a propagated CTCCreatureNavigation label.
#include "libpk/PKCTRList.h"

class CSoundControl;

template<class T> void PKCTRList<T>::Remove(T* item)
{
    m_pImpl->Remove(this, item);
}

template void PKCTRList<CSoundControl>::Remove(CSoundControl* item);

// PKCTRList<CAmbientSource>::Remove -- the list forwards to its container implementation (+4): container slot 6 (+0x18) Remove(owner, item)
// Leaf: ?Remove@?$PKCTRList@VCAmbientSource@@@@UAEXPAVCAmbientSource@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37FB0, thiscall, `ret 4`.
// Identity (descriptive; libpk has no PDB or RTTI): slot 8 of the PKCTRList<CAmbientSource> vtable 0x012B5298. The member is the libpk/PKCTRList.h
//   slot-8 forwarder (slot map there); the item type is the one of the landed ForEach 0x00C38070 in slot 10 of the same table. Every list instance has its own
//   byte-identical copy; the table separates them. Was a propagated CTCCreatureNavigation label.
#include "libpk/PKCTRList.h"

class CAmbientSource;

template<class T> void PKCTRList<T>::Remove(T* item)
{
    m_pImpl->Remove(this, item);
}

template void PKCTRList<CAmbientSource>::Remove(CAmbientSource* item);

// PKCTRList<CAmbientSource>::Find -- the list forwards to its container implementation (+4): container slot 7 (+0x1C) Find(comparator, item)
// Leaf: ?Find@?$PKCTRList@VCAmbientSource@@@@UAEPAVCAmbientSource@@PBV2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37F90, thiscall, `ret 4`.
// Identity (descriptive; libpk has no PDB or RTTI): slot 7 of the PKCTRList<CAmbientSource> vtable 0x012B5298. The member is the libpk/PKCTRList.h
//   slot-7 forwarder (slot map there); the item type is the one of the landed ForEach 0x00C38070 in slot 10 of the same table. Every list instance has its own
//   byte-identical copy; the table separates them. Was a propagated CTCCreatureNavigation label.
#include "libpk/PKCTRList.h"

class CAmbientSource;

template<class T> T* PKCTRList<T>::Find(const T* item)
{
    return static_cast<T*>(m_pImpl->Find(this, item));
}

template CAmbientSource* PKCTRList<CAmbientSource>::Find(const CAmbientSource* item);

// PKCTRList<CSoundEventEntry>::Find(const CSoundEventEntry* item) -- look the item up in the container implementation (+4, its slot 7)
// Leaf: ?Find@?$PKCTRList@UCSoundEventEntry@@@@UAEPAUCSoundEventEntry@@PBU2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C238A0, thiscall, `ret 4`.
// Identity (descriptive; libpk has no PDB or RTTI): slot 7 of the list tables 0x012b39f8, 0x012b3b58, 0x012b3d60; slot 10 of the same tables, 0x00C24940, is landed as PKCTRList<CSoundEventEntry>::ForEach.
//   Slot order and method names: libpk/PKCTRList.h. Was the generated link-only name Find_00c238a0.
#include "libpk/PKCTRList.h"

struct CSoundEventEntry;

template <class T> T* PKCTRList<T>::Find(const T* item)
{
    return static_cast<T*>(m_pImpl->Find(this, item));
}

template CSoundEventEntry* PKCTRList<CSoundEventEntry>::Find(const CSoundEventEntry* item);

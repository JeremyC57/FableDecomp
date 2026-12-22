// PKCTRList<CSoundEvent>::Remove(CSoundEvent* item) -- take the item out of the container implementation (+4, its slot 6)
// Leaf: ?Remove@?$PKCTRList@UCSoundEvent@@@@UAEXPAUCSoundEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C237B0, thiscall, `ret 4`.
// Identity (descriptive; libpk has no PDB or RTTI): slot 8 of the list tables 0x012b39b8, 0x012b3ac8, 0x012b3b10, 0x012b3c88, 0x012b3cd0, 0x012b3d18, 0x012b3f58; slot 10 of the same tables, 0x00C24480, is landed as PKCTRList<CSoundEvent>::ForEach.
//   Slot order and method names: libpk/PKCTRList.h. Was the generated link-only name Remove_00c237b0.
#include "libpk/PKCTRList.h"

struct CSoundEvent;

template <class T> void PKCTRList<T>::Remove(T* item)
{
    m_pImpl->Remove(this, item);
}

template void PKCTRList<CSoundEvent>::Remove(CSoundEvent* item);

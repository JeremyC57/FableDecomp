// PKCTRList<CPooledResource>::Remove(CPooledResource* item) -- take the item out of the container implementation (+4, its slot 6)
// Leaf: ?Remove@?$PKCTRList@VCPooledResource@@@@UAEXPAVCPooledResource@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C23590, thiscall, `ret 4`.
// Identity (descriptive; libpk has no PDB or RTTI): slot 8 of the list tables 0x012b3938, 0x012b3bf8, 0x012b3ec8; slot 10 of the same tables, 0x00C24320, is landed as PKCTRList<CPooledResource>::ForEach.
//   Slot order and method names: libpk/PKCTRList.h. Was the generated link-only name Remove_00c23590.
#include "libpk/PKCTRList.h"

class CPooledResource;

template <class T> void PKCTRList<T>::Remove(T* item)
{
    m_pImpl->Remove(this, item);
}

template void PKCTRList<CPooledResource>::Remove(CPooledResource* item);

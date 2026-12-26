// PKCTRList<CStreamSoundBank>::Remove(CStreamSoundBank* item) -- take the item out of the container implementation (+4, its slot 6)
// Leaf: ?Remove@?$PKCTRList@VCStreamSoundBank@@@@UAEXPAVCStreamSoundBank@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C09E80, thiscall, `ret 4`.
// Identity (descriptive; libpk has no PDB or RTTI): slot 8 of the list tables 0x012b1c00, 0x012b1c98, 0x012b1de0; slot 10 of the same tables, 0x00C0A3B0, is landed as PKCTRList<CStreamSoundBank>::ForEach.
//   Slot order and method names: libpk/PKCTRList.h. Was the generated link-only name Remove_00c09e80.
#include "libpk/PKCTRList.h"

class CStreamSoundBank;

template <class T> void PKCTRList<T>::Remove(T* item)
{
    m_pImpl->Remove(this, item);
}

template void PKCTRList<CStreamSoundBank>::Remove(CStreamSoundBank* item);

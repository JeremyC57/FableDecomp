// PKCTRList<CStreamSoundBank>::GetItemByIndex -- hands the call to the container (+4)
// Leaf: ?GetItemByIndex@?$PKCTRList@VCStreamSoundBank@@@@UAEPAVCStreamSoundBank@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C09EE0, 8 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 13 of the table 0x012B1C00, and of the two over it, 0x012B1DE0 and 0x012B1C98. Class: libpk/PKCTRList.h.
// Naming (kit C_BANK_CLASS_1, 2026-12-26): the self was ?GetItemByIndex@?$PKCTRList@VCUnprovenListItem_012b1c00@@@@UAEPAVCUnprovenListItem_012b1c00@@J@Z.
#include "libpk/PKCTRList.h"

class CStreamSoundBank;

template <class T> T* PKCTRList<T>::GetItemByIndex(long index)
{
    return static_cast<T*>(m_pImpl->GetItemByIndex(index));
}

template CStreamSoundBank* PKCTRList<CStreamSoundBank>::GetItemByIndex(long);
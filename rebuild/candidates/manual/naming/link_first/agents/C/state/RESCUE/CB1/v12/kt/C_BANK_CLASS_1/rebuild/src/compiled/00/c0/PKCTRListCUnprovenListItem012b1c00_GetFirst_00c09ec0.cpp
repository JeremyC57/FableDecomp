// PKCTRList<CStreamSoundBank>::GetFirst -- hands the call to the container (+4)
// Leaf: ?GetFirst@?$PKCTRList@VCStreamSoundBank@@@@UAEPAVCStreamSoundBank@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C09EC0, 8 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 11 of the table 0x012B1C00, and of the two over it, 0x012B1DE0 and 0x012B1C98. Class: libpk/PKCTRList.h.
// Naming (kit C_BANK_CLASS_1, 2026-12-26): the self was ?GetFirst@?$PKCTRList@VCUnprovenListItem_012b1c00@@@@UAEPAVCUnprovenListItem_012b1c00@@XZ.
#include "libpk/PKCTRList.h"

class CStreamSoundBank;

template <class T> T* PKCTRList<T>::GetFirst()
{
    return static_cast<T*>(m_pImpl->GetFirst());
}

template CStreamSoundBank* PKCTRList<CStreamSoundBank>::GetFirst();
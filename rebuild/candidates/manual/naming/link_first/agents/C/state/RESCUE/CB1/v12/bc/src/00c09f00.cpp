// PKCTRList<CStreamSoundBank>::GetCount -- hands the call to the container (+4)
// Leaf: ?GetCount@?$PKCTRList@VCStreamSoundBank@@@@UAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C09F00, 8 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 15 of the table 0x012B1C00, and of the two over it, 0x012B1DE0 and 0x012B1C98. Class: libpk/PKCTRList.h.
// Naming (kit C_BANK_CLASS_1, 2026-12-26): the self was ?GetCount@?$PKCTRList@VCUnprovenListItem_012b1c00@@@@UAEJXZ.
#include "libpk/PKCTRList.h"

class CStreamSoundBank;

template <class T> long PKCTRList<T>::GetCount()
{
    return m_pImpl->GetCount();
}

template long PKCTRList<CStreamSoundBank>::GetCount();
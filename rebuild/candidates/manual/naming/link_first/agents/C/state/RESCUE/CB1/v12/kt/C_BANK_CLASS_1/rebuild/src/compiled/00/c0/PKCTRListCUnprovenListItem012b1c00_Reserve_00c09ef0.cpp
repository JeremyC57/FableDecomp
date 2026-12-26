// PKCTRList<CStreamSoundBank>::Reserve -- hands the call to the container (+4)
// Leaf: ?Reserve@?$PKCTRList@VCStreamSoundBank@@@@UAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C09EF0, 8 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 14 of the table 0x012B1C00, and of the two over it, 0x012B1DE0 and 0x012B1C98. Class: libpk/PKCTRList.h.
// Naming (kit C_BANK_CLASS_1, 2026-12-26): the self was ?Reserve@?$PKCTRList@VCUnprovenListItem_012b1c00@@@@UAEXJ@Z.
#include "libpk/PKCTRList.h"

class CStreamSoundBank;

template <class T> void PKCTRList<T>::Reserve(long count)
{
    m_pImpl->Reserve(count);
}

template void PKCTRList<CStreamSoundBank>::Reserve(long);
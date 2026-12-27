// PKCTRList<CStreamSoundBank>::MorphToArray -- hands the call to the container (+4)
// Leaf: ?MorphToArray@?$PKCTRList@VCStreamSoundBank@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C09E40, 12 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 5 of the table 0x012B1C00, and of the two over it, 0x012B1DE0 and 0x012B1C98. Class: libpk/PKCTRList.h.
// Naming (kit C_BANK_CLASS_1, 2026-12-26): the self was ?MorphToArray_00c09e40@T@@QAEXXZ.
#include "libpk/PKCTRList.h"

class CStreamSoundBank;

template<class T> void PKCTRList<T>::MorphToArray()
{
    m_pImpl->MorphToArray(this);
}

template void PKCTRList<CStreamSoundBank>::MorphToArray();

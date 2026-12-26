// PKCTRList<CStreamSoundBank>::Add -- hands the call to the container (+4)
// Leaf: ?Add@?$PKCTRList@VCStreamSoundBank@@@@UAEXPAVCStreamSoundBank@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C09EA0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 9 of the table 0x012B1C00, and of the two over it, 0x012B1DE0 and 0x012B1C98. Class: libpk/PKCTRList.h.
// Naming (kit C_BANK_CLASS_1, 2026-12-26): the self was ?Add_00c09ea0@T@@QAEXH@Z.
#include "libpk/PKCTRList.h"

class CStreamSoundBank;

template<class T> void PKCTRList<T>::Add(T* item)
{
    m_pImpl->Add(this, item);
}

template void PKCTRList<CStreamSoundBank>::Add(CStreamSoundBank* item);

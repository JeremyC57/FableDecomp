// PKCTRList<CStreamSoundBank>::Find -- hands the call to the container (+4)
// Leaf: ?Find@?$PKCTRList@VCStreamSoundBank@@@@UAEPAVCStreamSoundBank@@PBV2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C09E60, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 7 of the table 0x012B1C00, and of the two over it, 0x012B1DE0 and 0x012B1C98. Class: libpk/PKCTRList.h.
// Naming (kit C_BANK_CLASS_1, 2026-12-26): the self was ?Find_00c09e60@T@@QAE_NPAX@Z.
#include "libpk/PKCTRList.h"

class CStreamSoundBank;

template<class T> T* PKCTRList<T>::Find(const T* item)
{
    return static_cast<T*>(m_pImpl->Find(this, item));
}

template CStreamSoundBank* PKCTRList<CStreamSoundBank>::Find(const CStreamSoundBank* item);

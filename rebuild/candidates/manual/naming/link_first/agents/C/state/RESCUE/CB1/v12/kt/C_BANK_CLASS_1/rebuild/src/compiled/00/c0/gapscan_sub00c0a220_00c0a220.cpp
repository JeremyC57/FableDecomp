// PKCTRUnkeyedList<CStreamSoundBank>::IsEqual -- whether the two are one bank
// Leaf: ?IsEqual@?$PKCTRUnkeyedList@VCStreamSoundBank@@@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0A220, 18 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 0 of the tables 0x012B1C98 (CSoundSystemList) and 0x012B1DE0, the list class below it. Classes: libpk/CSoundSystemOwner.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_BANK_CLASS_1, 2026-12-26): the self was ?PKCTRList_IsEqual_00c0a220@@YG_NPAX0@Z.
#define FABLE_RETAIL_PKCTRUNKEYEDLIST
#include "libpk/PKCTRKeyedList.h"

class CStreamSoundBank;                 // the item: libpk/CStreamSoundBank.h

template <class T>
int PKCTRUnkeyedList<T>::IsEqual(const void* a, const void* b) const
{
    return a == b;
}

template int PKCTRUnkeyedList<CStreamSoundBank>::IsEqual(const void* a, const void* b) const;

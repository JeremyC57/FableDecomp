// PKCTRUnkeyedList<CStreamSoundBank>::IsLess -- the order of two banks: by their addresses
// Leaf: ?IsLess@?$PKCTRUnkeyedList@VCStreamSoundBank@@@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0A240, 15 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 1 of the tables 0x012B1C98 (CSoundSystemList) and 0x012B1DE0, the list class below it. Classes: libpk/CSoundSystemOwner.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_BANK_CLASS_1, 2026-12-26): the self was ?PKCTRList_IsLess_00c0a240@@YGHII@Z.
#define FABLE_RETAIL_PKCTRUNKEYEDLIST
#include "libpk/PKCTRKeyedList.h"

class CStreamSoundBank;                 // the item: libpk/CStreamSoundBank.h

template <class T>
int PKCTRUnkeyedList<T>::IsLess(const void* a, const void* b) const
{
    return a < b;
}

template int PKCTRUnkeyedList<CStreamSoundBank>::IsLess(const void* a, const void* b) const;

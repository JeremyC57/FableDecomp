// PKCTRUnkeyedList<CStreamSoundBank>::TransferAllFrom -- reserves room for both counts, then takes every bank out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRUnkeyedList@VCStreamSoundBank@@@@UAEXPAV?$PKCTRList@VCStreamSoundBank@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0A1B0, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B1C98 (CSoundSystemList) and 0x012B1DE0, the list class below it. Classes: libpk/CSoundSystemOwner.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_BANK_CLASS_1, 2026-12-26): the function was TransferAllFrom, and its mangled name held the bank's older descriptive class name.
#define FABLE_RETAIL_PKCTRUNKEYEDLIST
#include "libpk/PKCTRKeyedList.h"

class CStreamSoundBank;                 // the item: libpk/CStreamSoundBank.h

template <class T>
void PKCTRUnkeyedList<T>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRUnkeyedList<CStreamSoundBank>::TransferAllFrom(PKCTRList<CStreamSoundBank>* source);

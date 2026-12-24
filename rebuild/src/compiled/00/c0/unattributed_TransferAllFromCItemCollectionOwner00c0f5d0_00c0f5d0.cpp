// PKCTRMultiKeyedList<CDriver, CSample*, &CDriver::GetSample>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRMultiKeyedList@UCDriver@@PAUCSample@@$1?GetSample@1@QBEABQAU2@XZ@@UAEXPAV?$PKCTRList@UCDriver@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F5D0, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B2350 (CDriverList) and 0x012B2488, the keyed list below it. Class: libpk/PKCTRKeyedList.h; item, key and list: libpk/CStreamSoundBank.h.
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the self was ?TransferAllFrom@CDriverList@@UAEXPAV?$PKCTRList@UCDriver@@@@@Z.
#define FABLE_RETAIL_BANK_LISTS
#include "libpk/CStreamSoundBank.h"

template <class T, class V, const V& (T::*Getter)() const>
void PKCTRMultiKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRMultiKeyedList<CDriver, CSample*, &CDriver::GetSample>::TransferAllFrom(PKCTRList<CDriver>* source);

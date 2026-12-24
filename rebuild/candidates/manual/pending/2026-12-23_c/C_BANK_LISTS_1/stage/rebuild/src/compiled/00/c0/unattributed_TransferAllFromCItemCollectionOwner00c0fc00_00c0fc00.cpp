// PKCTRKeyedList<CBufferedSample, unsigned long, &CBufferedSample::GetPosition>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRKeyedList@UCBufferedSample@@K$1?GetPosition@1@QBEABKXZ@@UAEXPAV?$PKCTRList@UCBufferedSample@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0FC00, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B2560 (CBufferedSampleList) and 0x012B2440, the keyed list below it. Class: libpk/PKCTRKeyedList.h; item, key and list: libpk/CStreamSoundBank.h.
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the self was ?TransferAllFrom@CBufferedSampleList@@UAEXPAV?$PKCTRList@UCBufferedSample@@@@@Z.
#define FABLE_RETAIL_BANK_LISTS
#include "libpk/CStreamSoundBank.h"

template <class T, class V, const V& (T::*Getter)() const>
void PKCTRKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRKeyedList<CBufferedSample, unsigned long, &CBufferedSample::GetPosition>::TransferAllFrom(PKCTRList<CBufferedSample>* source);

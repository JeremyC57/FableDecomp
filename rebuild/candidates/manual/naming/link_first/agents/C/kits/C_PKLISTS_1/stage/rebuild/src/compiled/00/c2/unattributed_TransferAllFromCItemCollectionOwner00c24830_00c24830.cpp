// PKCTRMultiKeyedList<CCodaPlayback, unsigned long, &CCodaPlayback::GetPriority>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRMultiKeyedList@UCCodaPlayback@@K$1?GetPriority@1@QBEABKXZ@@UAEXPAV?$PKCTRList@UCCodaPlayback@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C24830, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B3B58 (CPlaybackPriorityList) and 0x012B3D60, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?TransferAllFrom@CSoundEventEntryQueue@@UAEXPAV?$PKCTRList@UCSoundEventEntry@@@@@Z.
#include "libpk/CSoundEventLists.h"

template <class T, class V, const V& (T::*Getter)() const>
void PKCTRMultiKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRMultiKeyedList<CCodaPlayback, unsigned long, &CCodaPlayback::GetPriority>::TransferAllFrom(PKCTRList<CCodaPlayback>* source);

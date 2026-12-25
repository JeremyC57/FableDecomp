// PKCTRKeyedList<CSoundEvent, CSampleRef, &CSoundEvent::GetSampleRef>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRKeyedList@UCSoundEvent@@VCSampleRef@@$1?GetSampleRef@1@QBEABV2@XZ@@UAEXPAV?$PKCTRList@UCSoundEvent@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C246D0, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B3B10 (CListeningEventList) and 0x012B3D18, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?TransferAllFrom@CListeningEventList@@UAEXPAV?$PKCTRList@UCSoundEvent@@@@@Z.
#include "libpk/CSoundEventLists.h"

template <class T, class V, const V& (T::*Getter)() const>
void PKCTRKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRKeyedList<CSoundEvent, CSampleRef, &CSoundEvent::GetSampleRef>::TransferAllFrom(PKCTRList<CSoundEvent>* source);

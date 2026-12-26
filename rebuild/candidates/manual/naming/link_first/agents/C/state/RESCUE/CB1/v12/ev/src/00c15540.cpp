// PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>::TransferAllFrom -- reserves room for both counts, then takes every channel out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRMultiKeyedList@VCSoundAtmosChannel@@PAVCBank@LHA@@$1?GetBank@1@QBEABQAV23@XZ@@UAEXPAV?$PKCTRList@VCSoundAtmosChannel@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C15540, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B28D8 (the channels of the atmosphere system, member +0x40 of PKCDeferredBank) and 0x012B2968.
// Naming (kit C_EVENT_LISTS_1, 2026-12-26): the self was ?TransferAllFrom@CEventIndex@@UAEXPAV?$PKCTRList@UCEvent@@@@@Z.
#include "libpk/CSoundAtmos.h"

template <class T, class V, const V& (T::*Getter)() const>
void PKCTRMultiKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>::TransferAllFrom(PKCTRList<CSoundAtmosChannel>* source);

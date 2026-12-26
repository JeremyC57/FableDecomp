// PKCTRUnkeyedList<CSoundAtmosChannel>::TransferAllFrom -- reserves room for both counts, then takes every channel out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRUnkeyedList@VCSoundAtmosChannel@@@@UAEXPAV?$PKCTRList@VCSoundAtmosChannel@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2CDC0, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B46B8 (the channels of one atmosphere, member +0x08 of CSoundAtmos) and 0x012B4670.
// Naming (kit C_EVENT_LISTS_1, 2026-12-26): the self was ?TransferAllFrom@CEventContainer@@UAEXPAV?$PKCTRList@UCEvent@@@@@Z.
#include "libpk/CSoundAtmos.h"

template <class T>
void PKCTRUnkeyedList<T>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRUnkeyedList<CSoundAtmosChannel>::TransferAllFrom(PKCTRList<CSoundAtmosChannel>* source);

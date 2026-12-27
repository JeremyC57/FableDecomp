// PKCTRKeyedList<CStreamBuffer, CSample*, &CStreamBuffer::GetSample>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRKeyedList@UCStreamBuffer@@PAUCSample@@$1?GetSample@1@QBEABQAU2@XZ@@UAEXPAV?$PKCTRList@UCStreamBuffer@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C24A30, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B3BA8 (CCachedBufferList) and 0x012B3DA8, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?TransferAllFrom@CCachedBufferList@@UAEXPAV?$PKCTRList@UCStreamBuffer@@@@@Z.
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

template void PKCTRKeyedList<CStreamBuffer, CSample*, &CStreamBuffer::GetSample>::TransferAllFrom(PKCTRList<CStreamBuffer>* source);

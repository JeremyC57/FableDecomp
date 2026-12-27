// PKCTRKeyedList<CAmbientSource, void*, &CAmbientSource::GetDefinition>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRKeyedList@VCAmbientSource@@PAX$1?GetDefinition@1@QBEABQAXXZ@@UAEXPAV?$PKCTRList@VCAmbientSource@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38130, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B5328 (CAmbientSourceList) and 0x012B52E0, the keyed list below it. Classes: libpk/CAmbientSourceList.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?TransferAllFrom@CAmbientSourceList@@UAEXPAV?$PKCTRList@VCAmbientSource@@@@@Z.
#include "libpk/CAmbientSourceList.h"

template <class T, class V, const V& (T::*Getter)() const>
void PKCTRKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRKeyedList<CAmbientSource, void*, &CAmbientSource::GetDefinition>::TransferAllFrom(PKCTRList<CAmbientSource>* source);

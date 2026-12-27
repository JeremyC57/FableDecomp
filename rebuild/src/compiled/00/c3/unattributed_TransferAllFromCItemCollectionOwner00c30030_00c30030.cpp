// PKCTRKeyedList<SDriverRecord, unsigned long, &SDriverRecord::GetNumber>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRKeyedList@USDriverRecord@@K$1?GetNumber@1@QBEABKXZ@@UAEXPAV?$PKCTRList@USDriverRecord@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C30030, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B4B90 (CDriverRecordList) and 0x012B4AB8, the keyed list below it. Classes: libpk/CBankRecordLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?TransferAllFrom@?$CRecordList@USDriverRecord@@@@UAEXPAV?$PKCTRList@USDriverRecord@@@@@Z.
#include "libpk/CBankRecordLists.h"

template <class T, class V, const V& (T::*Getter)() const>
void PKCTRKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRKeyedList<SDriverRecord, unsigned long, &SDriverRecord::GetNumber>::TransferAllFrom(PKCTRList<SDriverRecord>* source);

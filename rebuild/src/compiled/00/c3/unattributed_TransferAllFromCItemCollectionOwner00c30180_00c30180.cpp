// PKCTRKeyedList<CEventRecord, CString, &CEventRecord::GetName>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRKeyedList@UCEventRecord@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAEXPAV?$PKCTRList@UCEventRecord@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C30180, 100 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 16 of the tables 0x012B4BD8 (CEventRecordList) and 0x012B4B00, the keyed list below it. Classes: libpk/CBankRecordLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?TransferAllFrom@?$CBankRecordList@UCEventRecord@@@@UAEXPAV?$PKCTRList@UCEventRecord@@@@@Z.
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

template void PKCTRKeyedList<CEventRecord, CString, &CEventRecord::GetName>::TransferAllFrom(PKCTRList<CEventRecord>* source);

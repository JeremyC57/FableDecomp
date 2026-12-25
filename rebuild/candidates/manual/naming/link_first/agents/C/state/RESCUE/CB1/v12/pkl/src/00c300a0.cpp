// PKCTRKeyedList<SDriverRecord, unsigned long, &SDriverRecord::GetNumber>::FindByKey -- asks the container (+4, its slot 8) for the first driver record with this number
// Leaf: ?FindByKey@?$PKCTRKeyedList@USDriverRecord@@K$1?GetNumber@1@QBEABKXZ@@UAEPAUSDriverRecord@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C300A0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 17 of the tables 0x012B4B90 (CDriverRecordList) and 0x012B4AB8, the keyed list below it. Classes: libpk/CBankRecordLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?ForwardToMemberVirtual_00c300a0@T@@QAEXH@Z.
#include "libpk/CBankRecordLists.h"

template <class T, class V, const V& (T::*Getter)() const>
T* PKCTRKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template SDriverRecord* PKCTRKeyedList<SDriverRecord, unsigned long, &SDriverRecord::GetNumber>::FindByKey(const unsigned long& key);

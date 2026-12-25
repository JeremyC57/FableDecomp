// PKCTRKeyedList<SSampleHeader, unsigned long, &SSampleHeader::GetNumber>::FindByKey -- asks the container (+4, its slot 8) for the first sample record with this number
// Leaf: ?FindByKey@?$PKCTRKeyedList@USSampleHeader@@K$1?GetNumber@1@QBEABKXZ@@UAEPAUSSampleHeader@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2FF50, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 17 of the tables 0x012B4B48 (CSampleHeaderList) and 0x012B4A70, the keyed list below it. Classes: libpk/CBankRecordLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?ForwardToMemberVirtual_00c2ff50@T@@QAEXH@Z.
#include "libpk/CBankRecordLists.h"

template <class T, class V, const V& (T::*Getter)() const>
T* PKCTRKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template SSampleHeader* PKCTRKeyedList<SSampleHeader, unsigned long, &SSampleHeader::GetNumber>::FindByKey(const unsigned long& key);

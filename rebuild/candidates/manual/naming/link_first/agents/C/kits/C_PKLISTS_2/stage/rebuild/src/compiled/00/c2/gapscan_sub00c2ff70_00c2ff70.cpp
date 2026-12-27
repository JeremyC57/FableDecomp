// PKCTRKeyedList<SSampleHeader, unsigned long, &SSampleHeader::GetNumber>::IsEqual -- whether two of the sample records have the same number
// Leaf: ?IsEqual@?$PKCTRKeyedList@USSampleHeader@@K$1?GetNumber@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2FF70, 20 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 0 of the tables 0x012B4B48 (CSampleHeaderList) and 0x012B4A70, the keyed list below it. Classes: libpk/CBankRecordLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_IsEqual_00c2ff70@@YG_NPAUT@@0@Z.
#include "libpk/CBankRecordLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsEqual(const void* a, const void* b) const
{
    return (static_cast<const T*>(a)->*Getter)() == (static_cast<const T*>(b)->*Getter)();
}

template int PKCTRKeyedList<SSampleHeader, unsigned long, &SSampleHeader::GetNumber>::IsEqual(const void* a, const void* b) const;
